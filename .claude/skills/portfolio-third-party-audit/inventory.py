"""Third-party inventory for the portfolio repo: everything in it that someone else made.

Step 1 of /portfolio-third-party-audit. Run from anywhere inside the repo:
    python .claude/skills/portfolio-third-party-audit/inventory.py
Prints a bill of materials (one row per owner and license, with the evidence it
was found by), then the PDFs whose origin is not recorded, then findings: content
whose license may not allow publishing it here, or whose terms may not be met.
Covers tracked files, untracked files that are not ignored (the next `git add -A`
would publish them), and the names of deleted files still in git history.
Exit code is 1 when any HIGH finding is reported, 0 otherwise.
"""
import fnmatch
import hashlib
import os
import re
import struct
import subprocess
import sys
import zlib
from collections import Counter, defaultdict

sys.stdout.reconfigure(encoding="utf-8", errors="replace")

ROOT = subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip()
os.chdir(ROOT)


def git(*args):
    try:
        return subprocess.check_output(["git", *args], text=True, encoding="utf-8",
                                       stderr=subprocess.DEVNULL).splitlines()
    except subprocess.CalledProcessError:
        return []


DELETED = set(git("ls-files", "--deleted"))
FILES = [f for f in git("ls-files") if f not in DELETED]
UNTRACKED = set(git("ls-files", "--others", "--exclude-standard"))
SELF = ".claude/skills/portfolio-third-party-audit/"  # this file contains the patterns it searches for
ALL = sorted(f for f in set(FILES) | UNTRACKED if not f.startswith(SELF) and os.path.isfile(f))
APPROVED_FILE = SELF + "approved-components.txt"

_up = git("rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{u}")
UPSTREAM = _up[0] if _up else ""
PUBLISHED = set(git("log", UPSTREAM, "--format=", "--name-only")) if UPSTREAM else set()

APPROVED = []
if os.path.exists(APPROVED_FILE):
    for line in open(APPROVED_FILE, encoding="utf-8"):
        line = line.split("#", 1)[0].strip()
        if len(line.split()) >= 2:
            glob, kind = line.rsplit(None, 1)  # the glob may contain spaces; the kind is the last word
            APPROVED.append((glob, kind))

findings = []


def flag(level, f, kind, msg):
    if any(fnmatch.fnmatch(f, g) and k in (kind, "*") for g, k in APPROVED):
        return
    pushed = f in PUBLISHED or (f.endswith("/") and any(p.startswith(f) for p in PUBLISHED))
    state = " [untracked]" if f in UNTRACKED else (" [pushed]" if pushed else "")
    findings.append((level, f, f"{kind}: {msg}{state}"))


def canon(name):
    """Comparison key for an owner name: its first two words, lowercase ("Arm Limited" = "ARM Limited")."""
    return " ".join(re.findall(r"[a-z0-9]+", name.lower())[:2])


# The owner's own names (the company and every commit author), read at run time so
# they are never written into this file. Content by them is not third-party.
OWNER = {"aozora"} | {canon(n) for n in git("log", "--format=%an")} - {""}


def is_owner(name):
    return any(canon(name).startswith(o) or o in name.lower() for o in OWNER)


LICENSE_FILE = re.compile(r"(?i)(^|/)(licen[cs]e|copying|notice)(\.(md|txt|rst))?$")
LICENSES = [  # (name, pattern), first match wins
    ("AGPL-3.0", r"GNU AFFERO GENERAL PUBLIC"),
    ("LGPL", r"GNU (?:LESSER|LIBRARY) GENERAL PUBLIC"),
    ("GPL", r"GNU GENERAL PUBLIC LICENSE"),
    ("MPL-2.0", r"Mozilla Public License"),
    ("OFL-1.1", r"SIL OPEN FONT LICENSE"),
    ("CC-BY-SA", r"Creative Commons(?s:.{0,200})Share-?Alike"),
    ("CC-BY-NC", r"Creative Commons(?s:.{0,200})Non-?Commercial"),
    ("CC-BY", r"Creative Commons"),
    ("Apache-2.0", r"Apache License,?\s+Version 2\.0"),
    ("MIT", r"Permission is hereby granted, free of charge"),
    ("BSD-3-Clause", r"Redistribution and use in source and binary forms(?s:.*)(?:Neither the name|endorse or promote)"),
    ("BSD-style", r"Redistribution and use in source and binary forms"),
    ("all rights reserved", r"(?i)all rights reserved|no license is granted"),
]
COPYLEFT = {"AGPL-3.0", "LGPL", "GPL", "MPL-2.0", "CC-BY-SA"}
NO_LICENSE = "none found"


def classify(text):
    for name, pat in LICENSES:
        if re.search(pat, text, re.I if name != "all rights reserved" else 0):
            return name
    return NO_LICENSE


SPDX = re.compile(r"SPDX-License-Identifier:\s*([A-Za-z0-9.+\-]+(?:\s+(?:OR|AND|WITH)\s+[A-Za-z0-9.+\-]+)*)")
COPYRIGHT = re.compile(r"(?i:copyright)(\s*(?:\([cC]\)|©|&copy;)?\s*(?:\d{4}(?:\s*[-–,]\s*\d{4})*)?\s*,?\s*)(?:by\s+)?"
                       r"([A-Z][^\n*#<>{}\[\]\"|]{2,80})")


def holder_of(text):
    """The first copyright holder named after "(c)", "©" or a year. Template lines
    ("Copyright {yyyy} {name}") and prose ("the copyright owner") are skipped."""
    for m in COPYRIGHT.finditer(text):
        lead, name = m.groups()
        if not re.search(r"\(c\)|©|&copy;|\d", lead, re.I):
            continue
        name = re.split(r"(?i)\.?\s*all rights reserved|\s+and/or its affiliates|\s{2,}|\.\s|\s\(|<", name)[0].strip(" .,;:-")
        # The FSF line in a GPL license file is the license text's copyright, not the code's.
        if len(name) > 2 and name.lower() not in ("notice", "holder", "holders", "owner", "owners")                 and not name.startswith("Free Software Foundation"):
            return name
    return None


def font_names(path):
    """Copyright (name ID 0) and license (ID 13) strings from a TrueType/OpenType name table."""
    d = open(path, "rb").read()
    out = {}
    try:
        n = int.from_bytes(d[4:6], "big")
        off = next(int.from_bytes(d[12 + 16 * i + 8:12 + 16 * i + 12], "big")
                   for i in range(n) if d[12 + 16 * i:16 + 16 * i] == b"name")
        count, strings = struct.unpack(">HH", d[off + 2:off + 6])
        for j in range(count):
            pid, _, _, nid, length, o = struct.unpack(">HHHHHH", d[off + 6 + 12 * j:off + 18 + 12 * j])
            if nid in (0, 13) and nid not in out:
                raw = d[off + strings + o:off + strings + o + length]
                out[nid] = raw.decode("utf-16-be", "replace") if pid in (0, 3) else raw.decode("latin-1")
    except (StopIteration, struct.error):
        pass
    return out


FONT_OR_IMAGE = re.compile(rb"/Image|/Length[123]\b|/Type1C|/CIDFontType0C|/OpenType")


def pdf_text(path, budget=8_000_000):
    """Best-effort PDF text: raw bytes plus Flate streams that are not images or embedded
    fonts (font programs carry their foundry's license text). Finds metadata, stamps and
    simply encoded text; can miss text drawn with subset fonts."""
    data = open(path, "rb").read()
    parts, used = [data], 0
    for m in re.finditer(rb"stream\r?\n", data):
        head = data[max(0, m.start() - 300):m.start()]
        if b"FlateDecode" not in head or FONT_OR_IMAGE.search(head):
            continue
        end = data.find(b"endstream", m.end())
        if end < 0:
            break
        try:
            out = zlib.decompressobj().decompress(data[m.end():end], budget - used)
        except zlib.error:
            continue
        parts.append(out)
        used += len(out)
        if used >= budget:
            break
    return b"\n".join(parts).decode("latin-1")


# Standards bodies and paywalled-paper sites whose documents are licensed per user.
PUBLISHERS = re.compile(r"SAE International|Techstreet|IHS Markit|S&P Global|ANSI Webstore|BSI Standards|DIN Media|Beuth Verlag"
                        r"|IEEE Xplore|ASTM International|NFPA|Document Center|ISO copyright office")
STANDARD_NAME = re.compile(r"(?i)(?<![a-z0-9])(SAE[ _-]?J\d{3,}|ISO[ _-]?\d{4,}|IEC[ _-]?\d{4,}|IPC[ _-]?(?:A-)?\d{3,}"
                           r"|ASTM[ _-]?[A-Z]\d+|NFPA[ _-]?\d+|UL[ _-]?\d{3,}|MIL[ _-](?:STD|DTL|SPEC|PRF)[ _-]?\d+"
                           r"|IEEE[ _-]?(?:Std[ _-]?)?\d{3,})(?![0-9])")
# Stamps that tie a copy to one buyer or forbid passing it on.
LICENSE_STAMP = re.compile(r"(?i)\b(licensed to|licensee|single[- ]user licen[cs]e|not for (?:re)?distribution"
                           r"|no further reproduction|reproduction prohibited without)\b")
CAD = (".step", ".stp", ".sldprt", ".sldasm", ".igs", ".iges", ".x_t", ".stl", ".3mf", ".f3d", ".dwg", ".dxf",
       ".intlib", ".pcblib", ".schlib", ".kicad_mod", ".kicad_sym", ".bxl")  # mechanical and ECAD models
FONTS = (".ttf", ".otf", ".woff", ".woff2")
MCMASTER = re.compile(r"(?<![A-Za-z0-9])\d{4,5}[A-Z]\d{1,4}(?![0-9])")  # McMaster-Carr part numbers: 91020A430
# Areas the root LICENSE names as holding material that is not the owner's.
CATEGORIES = [
    ("Certifications/", "Certificates", "issued to the owner by the named body"),
    ("Projects/Professional-Projects/", "Employer and client work", "root LICENSE: the company claims no rights"),
    ("Projects/Academic-Work/", "Course and workshop work", "may build on files the course provided"),
]

# --- License files: every file beneath one belongs to its component.
COMPONENTS = {}  # directory -> (holder, license, license file)
for f in ALL:
    if LICENSE_FILE.search(f) and "/" in f:
        text = open(f, encoding="utf-8", errors="replace").read()
        COMPONENTS[os.path.dirname(f)] = (holder_of(text) or os.path.basename(os.path.dirname(f)), classify(text), f)


def digest(f):
    return hashlib.sha1(open(f, "rb").read()).hexdigest()


# Copies: a licensed file duplicated elsewhere must carry its license notice there too.
# Matched by size first, then content; files under 200 bytes are too generic to match.
LICENSED_COPIES = {}  # (size, sha1) -> (component dir, file)
for f in ALL:
    d = os.path.dirname(f)
    while d and d not in COMPONENTS:
        d = os.path.dirname(d)
    if d and f != COMPONENTS[d][2] and os.path.getsize(f) >= 200:
        LICENSED_COPIES.setdefault(os.path.getsize(f), {})[digest(f)] = (d, f)


def nearest_component(f):
    d = os.path.dirname(f)
    while d:
        if d in COMPONENTS:
            return COMPONENTS[d]
        d = os.path.dirname(d)
    return None


# --- Attribute every file to an owner and a license.
rows = defaultdict(lambda: {"names": Counter(), "files": [], "evidence": Counter()})
pdfs_to_open = []
for f in ALL:
    ext = os.path.splitext(f)[1].lower()
    holder = lic = evidence = None
    near = nearest_component(f)
    try:
        if ext in FONTS:
            names = font_names(f)
            c = names.get(0, "")
            holder = holder_of(c) or (re.search(r"(?i)created by\s*([^,\n]+)", c) or re.search(r"(.{1,40})", c) or [None, "?"])[1]
            lic = classify(names.get(13, "")) if 13 in names else (near[1] if near else NO_LICENSE)
            evidence = "font name table"
        elif not near and os.path.getsize(f) in LICENSED_COPIES and digest(f) in LICENSED_COPIES[os.path.getsize(f)]:
            d, original = LICENSED_COPIES[os.path.getsize(f)][digest(f)]
            holder, lic, evidence = COMPONENTS[d][0], COMPONENTS[d][1], "copy of a licensed file"
            if lic not in (NO_LICENSE, "all rights reserved"):
                flag("CHECK", f, "attribution", f"copy of {original} ({lic}) without its license beside it; "
                     f"the license asks for its notice to travel with every copy")
        elif f.startswith("Library/Parts/") and f.count("/") >= 3 and ext not in (".md", ".py"):
            folder = f.split("/")[2]
            holder = "McMaster-Carr" if MCMASTER.match(folder) else (folder.split("_", 1)[-1].split("-")[0] or "?")
            lic, evidence = "vendor terms", "Library/Parts folder name"
        elif "/Vendor-Docs/" in f and ext != ".md":
            words = os.path.splitext(os.path.basename(f))[0].split("_")
            two = len(words) > 1 and words[1].isalpha() and words[1][:1].isupper()
            holder = " ".join(words[:2]) if two else re.split(r"[-\s]", words[0])[0]
            lic, evidence = "vendor terms", "Vendor-Docs folder"
        elif ext != ".pdf" and os.path.getsize(f) <= 2_000_000:
            head = open(f, "rb").read(8192)
            if b"\0" not in head and not LICENSE_FILE.search(f):
                text = head.decode("utf-8", "replace")
                spdx, h = SPDX.search(text), holder_of(text)
                if h and is_owner(h):
                    continue
                if spdx or h:
                    holder = h or (near[0] if near else "?")
                    lic = spdx.group(1) if spdx else (near[1] if near else NO_LICENSE)
                    evidence = "SPDX header" if spdx else ("LICENSE file" if near else "copyright header only")
        if holder is None and near:
            holder, lic, evidence = near[0], near[1], "LICENSE file"
        if ext == ".pdf" and holder is None and not f.startswith("Certifications/"):
            pdfs_to_open.append(f)
        if ext == ".pdf" and not f.startswith("Certifications/"):
            text = pdf_text(f)
            pub, stamp = PUBLISHERS.search(text), LICENSE_STAMP.search(text)
            if pub and stamp:
                flag("HIGH", f, "standard", f"PDF names \"{pub.group(0)}\" and carries \"{stamp.group(0)}\": "
                     "a per-user licensed copy, which may not be redistributed")
            elif pub:
                flag("CHECK", f, "standard", f"PDF mentions \"{pub.group(0)}\"; if it is a copy of their document, "
                     "it is licensed per user")
            elif stamp:
                flag("CHECK", f, "licensed", f"PDF carries \"{stamp.group(0)}\"")
            if STANDARD_NAME.search(os.path.basename(f)):
                flag("CHECK", f, "standard", "name looks like a purchased standard; standards are licensed per user")
    except OSError:
        continue
    if holder is None or is_owner(holder):
        continue
    key = (canon(holder) or holder, lic)
    rows[key]["names"][holder] += 1
    rows[key]["files"].append(f)
    rows[key]["evidence"][evidence] += 1

# Deleted from the working tree but still in every clone.
EVER = set(git("log", "--all", "--format=", "--name-only", "--diff-filter=A"))
for f in sorted(EVER - set(FILES) - UNTRACKED):
    if f.lower().endswith(".pdf") and not f.startswith("Certifications/") and STANDARD_NAME.search(os.path.basename(f)):
        flag("CHECK", f, "standard", "name looks like a purchased standard (deleted, still in git history)")


def common_root(paths):
    out = []
    for seg in zip(*(p.split("/")[:-1] for p in paths)):
        if len(set(seg)) > 1:
            break
        out.append(seg[0])
    if out:
        return "/".join(out) + "/"
    tops = sorted({"/".join(p.split("/")[:2]) + "/" for p in paths})  # no shared folder: name where it lives
    return ", ".join(tops[:3]) + (f" (+{len(tops) - 3})" if len(tops) > 3 else "")


# --- Findings from the attribution.
table = []
for (_, lic), r in rows.items():
    holder = r["names"].most_common(1)[0][0]
    where = common_root(r["files"])
    exts = {os.path.splitext(x)[1].lower() for x in r["files"]}
    table.append((holder, lic, ", ".join(e for e, _ in r["evidence"].most_common()), len(r["files"]), where))
    if lic == NO_LICENSE:
        flag("CHECK", where, "nolicense", f"{holder}: copyright notice but no license found beside it, "
             "so all rights are reserved by default")
    elif lic in COPYLEFT or lic.split("-or-")[0] in COPYLEFT:
        flag("CHECK", where, "copyleft", f"{holder}, {lic}: may be published, but its license text must be "
             "included and changes stay under the same license")
    elif lic == "CC-BY-NC":
        flag("CHECK", where, "noncommercial", f"{holder}: non-commercial license; confirm this use qualifies")
    elif lic == "all rights reserved":
        flag("CHECK", where, "proprietary", f"{holder}: all rights reserved and no permission recorded")
    if lic == "vendor terms" and exts & set(CAD):
        cad = sorted({os.path.dirname(x) + "/" for x in r["files"] if os.path.splitext(x)[1].lower() in CAD})
        for d in cad:
            flag("CHECK", d, "vendorcad", f"{holder} CAD model: confirm the vendor's download terms allow "
                 "re-hosting it (a link to the vendor's page is the safe alternative)")

# --- Print.
table.sort(key=lambda t: (t[1] == "vendor terms", -t[3], t[0].lower()))
print(f"THIRD-PARTY INVENTORY  (content made by someone else; upstream: {UPSTREAM or 'none'})")
print(f"{'Owner':34} {'License':20} {'Evidence':40} {'Files':>5}  Where")
for holder, lic, ev, n, where in table:
    print(f"{holder[:34]:34} {lic[:20]:20} {ev[:40]:40} {n:5}  {where}")
print()
for prefix, label, note in CATEGORIES:
    n = sum(1 for f in ALL if f.startswith(prefix))
    if n:
        print(f"{label} ({note}): {n} files in {prefix}")
if pdfs_to_open:
    print(f"\nPDFS TO OPEN  ({len(pdfs_to_open)}; origin not recorded: the owner's own export, or someone else's?)")
    for f in pdfs_to_open:
        print(f"  {f}")
order = {"HIGH": 0, "CHECK": 1}
findings = sorted(set(findings), key=lambda x: (order[x[0]], x[1]))
print(f"\nFINDINGS")
for level, path, msg in findings:
    print(f"{level:5}  {path}  {msg}")
high = sum(1 for x in findings if x[0] == "HIGH")
print(f"\n{len(table)} components, {high} high, {len(findings) - high} to check")
sys.exit(1 if high else 0)
