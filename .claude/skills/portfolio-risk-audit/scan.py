"""Vulnerability scan for the portfolio repo: things that should not be public.

Step 2 of /portfolio-risk-audit. Run from anywhere inside the repo:
    python .claude/skills/portfolio-risk-audit/scan.py
Looks for secrets and keys, personal data, photo GPS and confidentiality markings
in tracked files, untracked files that are not ignored (the next `git add -A`
would publish them), and deleted files that are still in git history (every
clone has them). Licensing of other people's content is /portfolio-third-party-audit.
Prints HIGH/CHECK findings with matched values masked.
Exit code is 1 when any HIGH finding is reported, 0 otherwise.
"""
import fnmatch
import os
import re
import subprocess
import sys
import zipfile
import zlib
from collections import defaultdict

sys.stdout.reconfigure(encoding="utf-8", errors="replace")

ROOT = subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip()
os.chdir(ROOT)


def _ls_files(*args):
    return subprocess.check_output(["git", "ls-files", *args], text=True, encoding="utf-8").splitlines()


# A tracked file deleted in the working tree has nothing on disk to check.
DELETED = set(_ls_files("--deleted"))
FILES = [f for f in _ls_files() if f not in DELETED]
EXTS = {os.path.splitext(f)[1].lower() for f in FILES} - {""}  # every file extension the repo uses


# HIGH means almost certainly sensitive; CHECK means a person has to look. Matched
# values are masked so the report itself never republishes them.
exposure = []
SELF = ".claude/skills/portfolio-risk-audit/"  # this skill's files contain the patterns it searches for
ALLOW_FILE = SELF + "accepted-risks.txt"
UNTRACKED = set(_ls_files("--others", "--exclude-standard"))
# Third-party and generated source (Renesas FSP, SEGGER RTT): scanned for secrets,
# but their vendor emails, license text and the like are not the owner's data.
VENDOR = re.compile(r"/(ra|ra_gen|ra_cfg|SEGGER_RTT)/")

ALLOW = []
if os.path.exists(ALLOW_FILE):
    for line in open(ALLOW_FILE, encoding="utf-8"):
        line = line.split("#", 1)[0].strip()
        if len(line.split()) >= 2:
            glob, kind = line.rsplit(None, 1)  # the glob may contain spaces; the kind is the last word
            ALLOW.append((glob, kind))


def _git_lines(*args):
    try:
        return subprocess.check_output(["git", *args], text=True, encoding="utf-8",
                                       stderr=subprocess.DEVNULL).splitlines()
    except subprocess.CalledProcessError:
        return []


# What the remote already has: a hit there is public now, so the secret needs rotating,
# not just deleting.
_up = _git_lines("rev-parse", "--abbrev-ref", "--symbolic-full-name", "@{u}")
UPSTREAM = _up[0] if _up else ""
PUBLISHED = set(_git_lines("log", UPSTREAM, "--format=", "--name-only")) if UPSTREAM else set()


def flag(level, f, kind, msg, line=None):
    if any(fnmatch.fnmatch(f, g) and k in (kind, "*") for g, k in ALLOW):
        return
    where = f"{f}:{line}" if line else f
    state = " [untracked]" if f in UNTRACKED else (" [pushed]" if f in PUBLISHED else "")
    exposure.append((level, where, f"{kind}: {msg}{state}"))


def mask(s):
    return f"{s[:4]}… ({len(s)} chars)"


SECRETS = [  # (level, label, pattern)
    ("HIGH", "private key block", re.compile(r"-----BEGIN (?:RSA |EC |DSA |OPENSSH |ENCRYPTED |PGP )?PRIVATE KEY(?: BLOCK)?-----")),
    ("HIGH", "AWS access key", re.compile(r"\b(?:AKIA|ASIA)[0-9A-Z]{16}\b")),
    ("HIGH", "GitHub token", re.compile(r"\b(?:gh[pousr]_[A-Za-z0-9]{36,}|github_pat_[A-Za-z0-9_]{40,})")),
    ("HIGH", "Slack token", re.compile(r"\bxox[abprs]-[A-Za-z0-9-]{10,}")),
    ("HIGH", "Google API key", re.compile(r"\bAIza[0-9A-Za-z_\-]{35}\b")),
    ("HIGH", "Stripe live key", re.compile(r"\b[rs]k_live_[0-9A-Za-z]{20,}")),
    ("HIGH", "Anthropic API key", re.compile(r"\bsk-ant-[A-Za-z0-9_\-]{20,}")),
    ("HIGH", "OpenAI API key", re.compile(r"\bsk-(?:proj-)?[A-Za-z0-9_\-]{32,}")),
    ("HIGH", "JSON web token", re.compile(r"\beyJ[A-Za-z0-9_-]{10,}\.eyJ[A-Za-z0-9_-]{10,}\.[A-Za-z0-9_-]{10,}")),
    ("CHECK", "password in a URL", re.compile(r"\b[a-z][a-z0-9+.-]*://[^/\s:@'\"]+:[^/\s@'\"]{3,}@")),
]
# A quoted value assigned to something named like a password or key, including
# `#define WIFI_PASS "..."` in sketches. Placeholder values are skipped.
ASSIGNED = re.compile(
    r"(?i)(?<![a-z0-9])([a-z0-9_]*(?:pass(?:word|wd|phrase)?|pwd|secret|api_?key|access_?key|auth_?token|token|psk)[a-z0-9_]*)"
    r"[\"']?\s*(?:\[\s*\])?\s*(?:[:=]|\s)\s*\(?\s*[\"']([^\"'\s]{4,})[\"']")
PLACEHOLDER = re.compile(r"(?i)^[x*.\-_#0]+$|your|change.?me|example|placeholder|dummy|sample|redacted|[<>]|^\$|^%|^(password|secret|token|none|null|empty|test)$")
# Git's pickaxe uses POSIX extended regex: the HIGH patterns above, rewritten without \b.
HISTORY_SECRETS = ("-----BEGIN [A-Z ]*PRIVATE KEY|AKIA[0-9A-Z]{16}|gh[pousr]_[A-Za-z0-9]{36}|github_pat_[A-Za-z0-9_]{40}"
                   "|xox[abprs]-[A-Za-z0-9-]{10}|AIza[0-9A-Za-z_-]{35}|[rs]k_live_[0-9A-Za-z]{20}|sk-ant-[A-Za-z0-9_-]{20}")

EMAIL = re.compile(r"(?<![\w.+-])([A-Za-z0-9._%+-]+)@([A-Za-z0-9-]+(?:\.[A-Za-z0-9-]+)*\.([A-Za-z]{2,}))\b")
EMAIL_OK = re.compile(r"(?i)(^|\.)(example\.(com|org|net)|users\.noreply\.github\.com)$")
# Role mailboxes (info@vendor.com) are published business contacts, not personal data.
EMAIL_OK_USER = re.compile(r"(?i)^(no-?reply|do-?not-?reply|git|info|sales|support|contact|hello|service|office|orders"
                           r"|admin|help|team|press|marketing|enquiries|inquiries|techsupport|customerservice)$")
NOT_TLD = EXTS | {".png", ".jpg", ".jpeg", ".gif", ".svg", ".webp", ".pdf"}
PHONE = re.compile(r"(?<![\w.+-])(?:\+?1[\s.-])?\(?[2-9]\d{2}\)?[\s.-][2-9]\d{2}[\s.-]\d{4}(?![\w.-])"
                   r"|(?<![\w+])\+[2-9]\d{0,2}[\s.-]\d{2,4}[\s.-]\d{3,4}[\s.-]\d{3,4}(?![\w.-])")
VIN = re.compile(r"\b[A-HJ-NPR-Z0-9]{17}\b")
# Confidentiality markings. License stamps ("licensed to", "single-user license") and
# purchased standards are licensing questions: /portfolio-third-party-audit finds them.
# "Do not share" is left out on purpose: in wiring notes it means "do not share a ground".
MARKERS = re.compile(r"\b(CONFIDENTIAL|PROPRIETARY)\b|(?i:\b(company confidential|internal use only|under nda|nda required"
                     r"|do not (?:distribute|copy)|trade secret)\b)")
KEY_FILES = re.compile(r"(?i)(^|/)(\.env(\.(?!(example|sample|template|dist)$)[^/]+)?|id_(rsa|dsa|ecdsa|ed25519)|\.git-credentials"
                       r"|_?\.?netrc|credentials[^/]*\.json|client_secret[^/]*\.json|service[-_]?account[^/]*\.json"
                       r"|[^/]+\.(p12|pfx|jks|keystore|kdbx|ppk|har))$")
MAYBE_KEY_FILES = re.compile(r"(?i)\.(pem|key)$")
RISKY_FILES = re.compile(r"(?i)(^|/)(\.npmrc|\.pypirc|settings\.local\.json|secrets?\.(h|hpp|json|ya?ml|toml|ini|py|js|ts|txt)"
                         r"|[^/]+\.(pcap|pcapng|sqlite3?|db|log|ovpn))$")
DOC_EXT = (".pdf", ".doc", ".docx", ".odt", ".rtf", ".xls", ".xlsx", ".csv", ".png", ".jpg", ".jpeg", ".heic", ".tif", ".tiff")
PERSONAL_NAME = re.compile(r"(?i)(?<![a-z])(resume|résumé|curriculum[ _-]?vitae|cv|transcripts?|passport|driver'?s?[ _-]?licen[cs]e"
                           r"|ssn|social[ _-]?security|w-?2|w-?9|1099|tax[ _-]?return|bank[ _-]?statement|pay[ _-]?stub|payslip"
                           r"|offer[ _-]?letter|nda|non[ _-]?disclosure|invoice|receipts?|signed|signature)(?![a-z])")
# Aozora company material (brand kit, templates, references, company docs) is the private
# Aozora-EE/Aozora-Internal repo, checked out at ~/Aozora-Internal since 2026-12-08. From
# 2026-12-07 it sat inside this tree at the path below, git-ignored, after being purged from
# this repo's history. None of it may be tracked here or sit in history, and no document
# should link to that path: the folder is not on GitHub, so the link is dead for a reader and
# tells them what is there. Scripts find the kit through the AOZORA_DIR environment variable
# or the default path in their header.
AOZORA_DIR = "Projects/Personal-Builds/01-Projects/Aozora/"   # the old in-tree path, kept as the guard
AOZORA_PATH = re.compile(r"01-Projects[/\\]Aozora")
AOZORA_PATH_OK = {".gitignore"}  # the guard ignore rule has to name the path


def vin_valid(v):
    """North American VIN check digit (position 9). Random 17-character strings almost never pass."""
    if not (re.search(r"[A-Z]", v) and re.search(r"\d", v)):
        return False
    values = {**{str(d): d for d in range(10)}, **dict(zip("ABCDEFGH", range(1, 9))),
              **dict(zip("JKLMN", range(1, 6))), "P": 7, "R": 9, **dict(zip("STUVWXYZ", range(2, 10)))}
    weights = (8, 7, 6, 5, 4, 3, 2, 10, 0, 9, 8, 7, 6, 5, 4, 3, 2)
    check = sum(values[c] * w for c, w in zip(v, weights)) % 11
    return v[8] == ("X" if check == 10 else str(check))


def name_checks(f, note=""):
    """Risks visible from the path alone. Also applied to files deleted but still in history."""
    base = f.rsplit("/", 1)[-1]
    stem, ext = os.path.splitext(base)
    if KEY_FILES.search(f):
        flag("HIGH", f, "keyfile", f"credential or key file{note}")
    elif RISKY_FILES.search(f):
        flag("CHECK", f, "riskyfile", f"file type that often holds secrets or captured data{note}")
    if ext.lower() in DOC_EXT and PERSONAL_NAME.search(stem):
        flag("CHECK", f, "personaldoc", f"name suggests a personal or contract document{note}")


def text_checks(f, text, line_offset=0, personal=True):
    numeric_ok = not f.lower().endswith(".svg")  # SVG path and coordinate data looks like phone numbers and VINs
    for i, line in enumerate(text.splitlines(), 1 + line_offset):
        for level, label, pat in SECRETS:
            m = pat.search(line)
            if m:
                flag(level, f, "secret", f"{label} ({mask(m.group(0))})", i)
                break
        else:
            m = ASSIGNED.search(line)
            if m and not PLACEHOLDER.search(m.group(2)):
                flag("CHECK", f, "secret", f"quoted value assigned to `{m.group(1)}` ({mask(m.group(2))})", i)
        if AOZORA_PATH.search(line) and f not in AOZORA_PATH_OK and not f.endswith(".py"):
            flag("CHECK", f, "aozora", "links to the git-ignored Aozora folder, which is not on GitHub; name the document instead", i)
        if not personal:
            continue
        for m in EMAIL.finditer(line):
            user, domain, tld = m.groups()
            if not (EMAIL_OK.search(domain) or EMAIL_OK_USER.match(user) or "." + tld.lower() in NOT_TLD):
                flag("CHECK", f, "email", f"email address ({mask(m.group(0))})", i)
        for m in PHONE.finditer(line) if numeric_ok else ():
            flag("CHECK", f, "phone", f"phone number ({mask(m.group(0))})", i)
        for m in VIN.finditer(line) if numeric_ok else ():
            if vin_valid(m.group(0)):
                flag("CHECK", f, "vin", f"vehicle identification number ({mask(m.group(0))})", i)
        m = MARKERS.search(line)
        if m:
            flag("CHECK", f, "marker", f"\"{m.group(0)}\" marking", i)


FONT_OR_IMAGE = re.compile(rb"/Image|/Length[123]\b|/Type1C|/CIDFontType0C|/OpenType")


def pdf_text(path, budget=8_000_000):
    """Best-effort PDF text: raw bytes plus Flate streams that are not images or embedded
    fonts (font programs carry their foundry's license text). Finds metadata and simply
    encoded text; can miss text drawn with subset fonts. Watermarks repeat on every page,
    so the first few MB of streams are enough."""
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


def exif_gps(path):
    """True when a JPEG or PNG carries GPS latitude or longitude in its EXIF block."""
    data = open(path, "rb").read()
    tiff = b""
    if data[:2] == b"\xff\xd8":
        i = 2
        while i + 4 <= len(data) and data[i] == 0xFF:
            marker, size = data[i + 1], int.from_bytes(data[i + 2:i + 4], "big")
            if marker == 0xE1 and data[i + 4:i + 10] == b"Exif\0\0":
                tiff = data[i + 10:i + 2 + size]
                break
            if marker in (0xDA, 0xD9):  # image data starts; metadata is always before it
                break
            i += 2 + size
    elif data[:8] == b"\x89PNG\r\n\x1a\n":
        j = data.find(b"eXIf")
        if j > 4:
            tiff = data[j + 4:j + 4 + int.from_bytes(data[j - 4:j], "big")]
    if tiff[:2] not in (b"II", b"MM"):
        return False
    order_ = "little" if tiff[:2] == b"II" else "big"

    def ifd(off):
        out = {}
        if not 0 < off < len(tiff) - 2:
            return out
        for k in range(min(int.from_bytes(tiff[off:off + 2], order_), 512)):
            e = off + 2 + 12 * k
            if e + 12 > len(tiff):
                break
            out[int.from_bytes(tiff[e:e + 2], order_)] = int.from_bytes(tiff[e + 8:e + 12], order_)
        return out

    gps_offset = ifd(int.from_bytes(tiff[4:8], order_)).get(0x8825)
    return bool(gps_offset) and bool({2, 4} & set(ifd(gps_offset)))


aozora_here = [f for f in sorted(set(FILES) | UNTRACKED) if f.startswith(AOZORA_DIR)]
if aozora_here:
    flag("HIGH", AOZORA_DIR, "aozora", f"{len(aozora_here)} company file(s) visible to git; the Aozora folder must stay ignored, check the .gitignore rule"
         + (" [untracked]" if all(f in UNTRACKED for f in aozora_here) else ""))

for f in sorted(set(FILES) | UNTRACKED):
    name_checks(f)
    if f.startswith(SELF) or not os.path.isfile(f):
        continue
    ext = os.path.splitext(f)[1].lower()
    personal = not VENDOR.search("/" + f)
    try:
        if MAYBE_KEY_FILES.search(f):
            if "PRIVATE KEY" in open(f, encoding="latin-1").read():
                flag("HIGH", f, "keyfile", "file holds a private key")
        if ext in (".jpg", ".jpeg", ".png") and exif_gps(f):
            flag("HIGH", f, "gps", "photo has GPS coordinates in its EXIF data (where it was taken)")
        if ext == ".pdf":
            text = pdf_text(f)
            m = MARKERS.search(text)
            if m:
                flag("CHECK", f, "marker", f"PDF contains \"{m.group(0)}\"")
            for level, label, pat in SECRETS[:-1]:
                if pat.search(text):
                    flag(level, f, "secret", f"PDF contains a {label}")
            continue
        if ext in (".xlsx", ".docx", ".pptx"):
            with zipfile.ZipFile(f) as z:
                xml = " ".join(z.read(n).decode("utf-8", "replace") for n in z.namelist()
                               if n.endswith(".xml") and ("sharedStrings" in n or "/document" in n or "/slides/" in n))
            text_checks(f, re.sub(r"<[^>]+>", " ", xml), personal=personal)
            continue
        if os.path.getsize(f) > 20_000_000:
            continue
        with open(f, "rb") as fh:
            raw = fh.read()
        if b"\0" in raw[:8192]:
            continue  # binary: CAD, images, archives
        text_checks(f, raw.decode("utf-8", "replace"), personal=personal)
    except (OSError, zipfile.BadZipFile):
        continue

# History: a file deleted from the working tree is still in every clone.
EVER = set(_git_lines("log", "--all", "--format=", "--name-only", "--diff-filter=A"))
aozora_hist = [f for f in EVER if f.startswith(AOZORA_DIR)]
if aozora_hist:
    flag("HIGH", AOZORA_DIR, "aozora", f"{len(aozora_hist)} company file(s) still in git history; the 2026-12-07 purge did not hold, history rewrite needed")
GONE = sorted(EVER - set(FILES) - UNTRACKED - set(aozora_hist))
for f in GONE:
    name_checks(f, " (deleted, still in git history)")
if GONE:
    # Bytes, not text: a text-mode pipe on Windows sends "\r\n", and "path\r" matches no ignore rule.
    ignored = subprocess.run(["git", "check-ignore", "--no-index", "--stdin"],
                             input=("\n".join(GONE) + "\n").encode("utf-8"),
                             capture_output=True).stdout.decode("utf-8").splitlines()
    by_dir = defaultdict(list)
    for f in ignored:
        by_dir[os.path.dirname(f)].append(f)
    for d, fs in sorted(by_dir.items()):
        if len(fs) > 3:
            flag("CHECK", d + "/", "history", f"{len(fs)} files now gitignored were committed before; still in history")
        else:
            for f in fs:
                flag("CHECK", f, "history", "now gitignored, but committed before; still in history")
hits = defaultdict(list)
commit = None
# --no-textconv/--no-ext-diff: search raw text diffs only. A user-level PDF or Office
# diff driver would otherwise run on every binary in history, and one failure aborts git.
scan = subprocess.run(["git", "log", "--all", "--no-textconv", "--no-ext-diff", f"-G{HISTORY_SECRETS}",
                       "--format=@%h", "--name-only"], capture_output=True, text=True, encoding="utf-8")
if scan.returncode:
    flag("HIGH", ".", "history", "git history secret scan failed, so past commits were NOT checked: "
         + (scan.stderr.strip().splitlines() or ["no error text"])[-1])
for line in scan.stdout.splitlines():
    if line.startswith("@"):
        commit = line[1:]
    elif line.strip() and not line.startswith(SELF):
        hits[line].append(commit)
for f, commits in sorted(hits.items()):
    flag("HIGH", f, "secret", f"secret-like text added or removed in commit(s) {', '.join(commits[:3])}; rotate it, history rewrite needed")


order = {"HIGH": 0, "CHECK": 1}
findings = sorted(set(exposure), key=lambda x: (order[x[0]], x[1]))
print(f"VULNERABILITY SCAN  (should not be public; values masked; upstream: {UPSTREAM or 'none'})")
for level, path, msg in findings:
    print(f"{level:5}  {path}  {msg}")
high = sum(1 for x in findings if x[0] == "HIGH")
print()
print(f"{high} high, {len(findings) - high} to check")
sys.exit(1 if high else 0)
