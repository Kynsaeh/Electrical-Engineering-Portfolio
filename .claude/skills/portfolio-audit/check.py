"""Mechanical consistency checks for the portfolio repo.

Run from anywhere inside the repo:  python .claude/skills/portfolio-audit/check.py
Checks tracked files only (git ls-files), so ignored local work never shows up.
Exit code is 1 when any ERROR is found, 0 otherwise.
"""
import os
import re
import subprocess
import sys
import urllib.parse

ROOT = subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip()
os.chdir(ROOT)
FILES = subprocess.check_output(["git", "ls-files"], text=True, encoding="utf-8").splitlines()
TRACKED = set(FILES)
DIRS = set()
for f in FILES:
    p = f
    while "/" in p:
        p = p.rsplit("/", 1)[0]
        DIRS.add(p)

# Dated session records describe the repo as it was that day; their paths are
# history, not links to keep alive.
HISTORICAL = ("/Handoffs/",)
# Skill files describe paths in projects they create or check, not in this repo.
NOT_LINKED = (".claude/",)

# Folder names the root README allows outside the Capitalized-Hyphen rule.
NAME_EXCEPTIONS = re.compile(r"^(src|blackmoon_[a-z0-9_]+|360training)$")
# Whole trees whose folder names a tool dictates (root README, "Folder naming").
NAME_EXEMPT_TREES = (
    "Projects/Academic-Work/IEEE-PCB-Workshop/Component_Library/",   # Altium library path the project resolves by name
    "Projects/Personal-Builds/00-Sandbox/Qt/HelloUser/",             # Qt Creator project folders
)
WORD = r"([0-9]+[A-Za-z]*|[A-Z][a-z0-9]*|[A-Z0-9]{2,}[a-z]?|SolidWorks|MathWorks|xTool|3D)"
FOLDER_NAME = re.compile(rf"^{WORD}(-({WORD}|and))*$")  # joining words stay lowercase
# Library/README.md names each part folder `<part number>_<description>`.
PART_FOLDER = re.compile(rf"^[0-9A-Z]+_{WORD}(-({WORD}|and))*$")

# Folders whose direct children are projects that must carry a README.md.
PROJECT_PARENTS = [
    "Projects/Professional-Projects",
    "Projects/Professional-Projects/2007-Porsche-997-EV-Conversion",
    "Projects/Personal-Builds/00-Sandbox",
    "Projects/Personal-Builds/01-Projects",
    "Projects/Academic-Work",
]

TEXT_EXT = (".md", ".txt", ".csv", ".ino", ".h", ".cpp", ".py", ".ps1", ".ini", ".code-workspace")

findings = []


def report(level, path, msg):
    findings.append((level, path, msg))


def exists(p):
    p = os.path.normpath(p).replace(os.sep, "/").rstrip("/")
    return p in TRACKED or p in DIRS or p == "."


def ancestors(d):
    out = [d]
    while "/" in out[-1]:
        out.append(out[-1].rsplit("/", 1)[0])
    return out + [""]


def children(d):
    prefix = d + "/"
    return {x[len(prefix):].split("/")[0] for x in DIRS if x.startswith(prefix)}


# 1. Markdown links and backtick paths
for f in FILES:
    if not f.lower().endswith(".md") or f.startswith(NOT_LINKED):
        continue
    base = os.path.dirname(f)
    historical = any(h in "/" + f for h in HISTORICAL)
    text = open(f, encoding="utf-8", errors="replace").read()
    body = re.sub(r"<!--.*?-->", "", text, flags=re.S)  # commented-out placeholders
    for m in re.finditer(r"\]\(([^)\s]+)\)", body):
        target = m.group(1)
        if re.match(r"(https?:|mailto:|#)", target):
            continue
        t = urllib.parse.unquote(target.split("#")[0])
        if not exists(os.path.join(base, t)):
            report("ERROR", f, f"broken link: {target}")
    if historical:
        continue
    for m in re.finditer(r"`([^`\n]+)`", body):
        t = m.group(1).strip()
        if "/" not in t or t.startswith(("/", "-", "http", "~")) or re.search(r"[<>*{}$=\s]", t):
            continue
        if re.fullmatch(r"[A-Za-z]+(/[A-Za-z]+)+(_\w+)?", t) and not re.search(r"\.[a-z0-9]+$|/$", t):
            continue  # slash-separated identifiers such as PrkSw/RevSw, not paths
        if re.fullmatch(r"[a-z0-9_]+/[a-z0-9_]+\.h", t):
            continue  # library #include such as driver/twai.h
        tt = t.rstrip("/")
        if any(exists(os.path.join(a, t)) for a in ancestors(base)):
            continue
        if any(x == tt or x.endswith("/" + tt) for x in DIRS | TRACKED):
            continue
        lower = tt.lower()
        if any(x.lower() == lower or x.lower().endswith("/" + lower) for x in DIRS | TRACKED):
            report("ERROR", f, f"path case mismatch: `{t}`")
        else:
            report("WARN", f, f"path not found (stale, or not written yet?): `{t}`")

# 2. Folder naming
for d in sorted(DIRS):
    name = d.rsplit("/", 1)[-1]
    if d.startswith(".") or NAME_EXCEPTIONS.match(name) or (d + "/").startswith(NAME_EXEMPT_TREES):
        continue
    if d.rsplit("/", 1)[0] == "Library/Parts" and PART_FOLDER.match(name):
        continue
    if not FOLDER_NAME.match(name):
        report("WARN", d + "/", "folder name breaks the root README naming rule")

# 3. Project folders without a README
for parent in PROJECT_PARENTS:
    for child in sorted(children(parent)):
        readme = f"{parent}/{child}/README.md"
        if readme not in TRACKED:
            report("ERROR", f"{parent}/{child}/", "project folder has no README.md")

# 4. Empty tracked files and redundant .gitkeep
for f in FILES:
    if f.endswith(".gitkeep"):
        d = os.path.dirname(f)
        if any(x != f and x.startswith(d + "/") for x in FILES):
            report("WARN", f, ".gitkeep in a folder that already has content")
    elif os.path.getsize(f) == 0:
        report("ERROR", f, "empty file")

# 5. Markdown table rows with the wrong column count
for f in FILES:
    if not f.lower().endswith(".md"):
        continue
    in_code, cols = False, None
    for i, line in enumerate(open(f, encoding="utf-8", errors="replace"), 1):
        if line.lstrip().startswith("```"):
            in_code = not in_code
        s = re.sub(r"`[^`]*`", "", line.strip().replace("\\|", ""))
        if in_code or not s.startswith("|"):
            cols = None
            continue
        n = s.count("|")
        if cols is None:
            cols = n
        elif n != cols:
            report("ERROR", f"{f}:{i}", f"table row has {n - 1} columns, header has {cols - 1}")

# 6. Employer-facing leaks: personal machine paths, open TODOs
for f in FILES:
    if not f.endswith(TEXT_EXT) or any(h in "/" + f for h in HISTORICAL):
        continue
    for i, line in enumerate(open(f, encoding="utf-8", errors="replace"), 1):
        if re.search(r"[A-Za-z]:\\Users\\", line):
            report("WARN", f"{f}:{i}", "personal machine path")
        if re.search(r"\b(TODO|FIXME|TBD)\b", line) and f.endswith(".md"):
            report("WARN", f"{f}:{i}", "open TODO/TBD in a document")

order = {"ERROR": 0, "WARN": 1}
for level, path, msg in sorted(findings, key=lambda x: (order[x[0]], x[1])):
    print(f"{level:5}  {path}  {msg}")
errors = sum(1 for x in findings if x[0] == "ERROR")
print(f"\n{errors} error(s), {len(findings) - errors} warning(s)")
sys.exit(1 if errors else 0)
