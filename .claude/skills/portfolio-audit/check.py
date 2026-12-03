"""Mechanical consistency checks for the portfolio repo.

Run from anywhere inside the repo:  python .claude/skills/portfolio-audit/check.py
Checks tracked files only (git ls-files), so ignored local work never shows up.
Prints every ERROR/WARN finding, then an inventory of every project for the
judgment pass in SKILL.md. Exit code is 1 when any ERROR is found, 0 otherwise.
"""
import os
import re
import subprocess
import sys
import urllib.parse
from collections import defaultdict

sys.stdout.reconfigure(encoding="utf-8", errors="replace")

ROOT = subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip()
os.chdir(ROOT)


def _ls_files(*args):
    return subprocess.check_output(["git", "ls-files", *args], text=True, encoding="utf-8").splitlines()

# A tracked file deleted in the working tree has nothing on disk to check; skip it rather than crash.
DELETED = set(_ls_files("--deleted"))
FILES = [f for f in _ls_files() if f not in DELETED]
TRACKED = set(FILES)
LOWER = {f.lower() for f in FILES}
DIRS = set()
for f in FILES:
    p = f
    while "/" in p:
        p = p.rsplit("/", 1)[0]
        DIRS.add(p)
DIR_NAMES = {d.rsplit("/", 1)[-1].lower() for d in DIRS}        # every folder basename in the repo
EXTS = {os.path.splitext(f)[1].lower() for f in FILES} - {""}   # every file extension the repo uses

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
    "Projects/Personal-Builds/00-Sandbox/Renesas/",                  # Renesas FSP project folders (ra/, ra_gen/, ...)
)
WORD = r"([0-9]+[A-Za-z]*|[A-Z][a-z0-9]*|[A-Z0-9]{2,}[a-z]?|SolidWorks|MathWorks|xTool|3D)"
FOLDER_NAME = re.compile(rf"^{WORD}(-({WORD}|and))*$")  # joining words stay lowercase
# Library/README.md names each part folder `<part number>_<description>`.
PART_FOLDER = re.compile(rf"^[0-9A-Z]+_{WORD}(-({WORD}|and))*$")

# Root README, "Inside each project": content folders, never sub-projects.
STANDARD_FOLDERS = {"Docs", "Electrical", "Mechanical", "Firmware", "Manufacturing", "Media"}

TEXT_EXT = (".md", ".txt", ".csv", ".ino", ".h", ".cpp", ".py", ".ps1", ".ini", ".code-workspace")
THIN_README = 4  # a project README with fewer non-blank lines than this reads as a placeholder

findings = []


def report(level, path, msg):
    findings.append((level, path, msg))


def norm(p):
    return os.path.normpath(p).replace(os.sep, "/").rstrip("/")


def exists(p):
    p = norm(p)
    return p in TRACKED or p in DIRS or p == "."


def ancestors(d):
    out = [d]
    while "/" in out[-1]:
        out.append(out[-1].rsplit("/", 1)[0])
    return out + [""]


def children(d):
    """Direct child folder names of d ("" = repo root, dot-folders excluded)."""
    prefix = d + "/" if d else ""
    return {x[len(prefix):].split("/")[0] for x in DIRS if x.startswith(prefix) and not x.startswith(".")}


def strip_comments(text):
    """Drop HTML comments (hidden when GitHub renders the page) but keep line numbers."""
    return re.sub(r"<!--.*?-->", lambda m: "\n" * m.group(0).count("\n"), text, flags=re.S)


def links(md_file):
    """Relative link targets in a markdown file, resolved against the repo root."""
    base = os.path.dirname(md_file)
    text = strip_comments(open(md_file, encoding="utf-8", errors="replace").read())
    out = set()
    for m in re.finditer(r"\]\(([^)\s]+)\)", text):
        t = m.group(1)
        if re.match(r"(https?:|mailto:|#)", t):
            continue
        out.add(norm(os.path.join(base, urllib.parse.unquote(t.split("#")[0]))))
    return out


def nonblank(path):
    return sum(1 for line in open(path, encoding="utf-8", errors="replace") if line.strip())


def looks_like_path(t):
    """A backtick token is a repo path when it starts in a real folder, ends in a
    real extension, or ends with a slash. Wire labels (`CHG-SIG.4A/4B`), pin names
    (`BTN_P/R/N/D`) and the like fail all three."""
    first = t.split("/")[0].lower()
    ext = os.path.splitext(t.rstrip("/"))[1].lower()
    return first in DIR_NAMES or ext in EXTS or t.endswith("/")


# Projects are the direct children of each professional program, each
# Personal-Builds group, and Academic-Work. Derived from the tree, so a new
# program or group is covered without editing a list here.
PROJECT_PARENTS = (
    ["Projects/Professional-Projects"]
    + sorted("Projects/Professional-Projects/" + c for c in children("Projects/Professional-Projects"))
    + sorted("Projects/Personal-Builds/" + c for c in children("Projects/Personal-Builds"))
    + ["Projects/Academic-Work"]
)
PROJECTS = [f"{p}/{c}" for p in PROJECT_PARENTS for c in sorted(children(p)) if c not in STANDARD_FOLDERS]


# 1. Markdown links and backtick paths
for f in FILES:
    if not f.lower().endswith(".md") or f.startswith(NOT_LINKED):
        continue
    base = os.path.dirname(f)
    historical = any(h in "/" + f for h in HISTORICAL)
    body = strip_comments(open(f, encoding="utf-8", errors="replace").read())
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
        if re.fullmatch(r"[a-z0-9_]+/[a-z0-9_]+\.h", t):
            continue  # library #include such as driver/twai.h
        if not looks_like_path(t):
            continue
        rest = body[m.end():body.find("\n", m.end())]
        if re.match(r"\s*\((not yet|not written|planned|to be written)\b", rest, re.I):
            continue  # the document says the file does not exist yet; nothing to verify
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

# 3. Project READMEs: missing, or too thin to say what the project is
for p in PROJECTS:
    readme = f"{p}/README.md"
    if readme not in TRACKED:
        report("ERROR", p + "/", "project folder has no README.md")
    elif 0 < nonblank(readme) < THIN_README:  # 0 lines is reported as an empty file below
        report("WARN", readme, f"thin README ({nonblank(readme)} non-blank lines)")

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

# 6. Employer-facing leaks: personal machine paths, open TODOs (one finding per file)
for f in FILES:
    if not f.endswith(TEXT_EXT) or any(h in "/" + f for h in HISTORICAL):
        continue
    text = open(f, encoding="utf-8", errors="replace").read()
    if f.endswith(".md"):
        text = strip_comments(text)
    todo = []
    for i, line in enumerate(text.splitlines(), 1):
        if re.search(r"[A-Za-z]:\\Users\\", line):
            report("WARN", f"{f}:{i}", "personal machine path")
        if f.endswith(".md") and not f.startswith(NOT_LINKED) and re.search(r"\b(TODO|FIXME|TBD)\b", line):
            todo.append(i)  # skill files describe this check; they are not employer-facing pages
    if len(todo) == 1:
        report("WARN", f"{f}:{todo[0]}", "open TODO/TBD in a document")
    elif todo:
        report("WARN", f"{f}:{todo[0]}-{todo[-1]}", f"open TODO/TBD in a document ({len(todo)} lines)")

# 7. Numbered sibling folders run in order from 00 or 01, no gaps, no repeats
for d in sorted(DIRS):
    numbered = sorted((int(m.group(1)), k) for k in children(d) if (m := re.match(r"(\d{2})-", k)))
    if len(numbered) < 2:
        continue
    seq = [n for n, _ in numbered]
    if seq[0] not in (0, 1) or seq != list(range(seq[0], seq[0] + len(seq))):
        report("WARN", d + "/", "numbered folders do not run in order: " + ", ".join(k for _, k in numbered))

# 8. Root README: "Mechanical/ SolidWorks models, with a STEP export beside each part"
no_step = defaultdict(lambda: [0, 0])
for f in FILES:
    if not f.lower().endswith(".sldprt") or "/Mechanical/" not in f:
        continue
    d = os.path.dirname(f)
    no_step[d][1] += 1
    stem = f[:-len(".sldprt")].lower()
    if stem + ".step" not in LOWER and stem + ".stp" not in LOWER:
        no_step[d][0] += 1
for d, (missing, total) in sorted(no_step.items()):
    if missing:
        report("WARN", d + "/", f"{missing} of {total} SolidWorks parts have no STEP export beside them")

# 9. Library: a folder per part with its datasheet, and everything listed in Library/README.md.
#    A 3D model is not required: electronic parts such as the Renesas MCU are datasheet-only.
lib_links = links("Library/README.md") if "Library/README.md" in TRACKED else set()
for part in sorted(children("Library/Parts")):
    folder = f"Library/Parts/{part}"
    exts = {os.path.splitext(x)[1].lower() for x in FILES if x.startswith(folder + "/")}
    if ".pdf" not in exts:
        report("WARN", folder + "/", "part folder has no datasheet (PDF)")
    if folder not in lib_links:
        report("WARN", folder + "/", "part is not listed in Library/README.md")
for x in sorted(children("Library") - {"Parts"}):
    if f"Library/{x}" not in lib_links and not any(l.startswith(f"Library/{x}/") for l in lib_links):
        report("WARN", f"Library/{x}/", "not listed in Library/README.md")
for x in FILES:
    if x.startswith("Library/Design-Guides/") and x not in lib_links:
        report("WARN", x, "design guide is not listed in Library/README.md")

# 10. Root README layout tree matches the real folders
root_md = open("README.md", encoding="utf-8", errors="replace").read()
block = re.search(r"^```[^\n]*\n(.*?)^```", root_md, flags=re.S | re.M)
if block:
    at = {0: ""}
    tree = {}                  # path -> trailing comment
    listed = defaultdict(set)  # parent path -> child names the tree shows
    for line in block.group(1).splitlines():
        m = re.match(r"^([│├└─\s]*)([^\s/#]+)/\s*(?:#\s*(.*))?$", line)
        if not m:
            continue
        depth = len(m.group(1)) // 4
        parent = at.get(depth - 1, "")
        path = f"{parent}/{m.group(2)}" if parent else m.group(2)
        at[depth] = path
        tree[path] = (m.group(3) or "").strip()
        listed[parent].add(m.group(2))
    for path, comment in sorted(tree.items()):
        if path not in DIRS:
            report("ERROR", "README.md", f"layout tree lists a folder that does not exist: {path}/")
            continue
        # A comment ending in a comma list of folder names must match the real children.
        if ":" in comment:
            items = [x.strip() for x in comment.split(":", 1)[1].split(",")]
            if items and all(re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9-]*", x) for x in items):
                real = children(path)
                for x in items:
                    if x not in real:
                        report("WARN", "README.md", f"layout tree names {x} under {path}/ but there is no such folder")
                for x in sorted(real - set(items)):
                    report("WARN", "README.md", f"layout tree comment for {path}/ does not mention {x}/")
    for parent, names in listed.items():
        for x in sorted(children(parent) - names):
            report("WARN", "README.md", f"folder missing from the layout tree: {parent + '/' if parent else ''}{x}/")
else:
    report("WARN", "README.md", "no fenced layout tree found")

# 11. Every certificate file has a row in the root README table
root_links = links("README.md")
for f in FILES:
    if f.startswith("Certifications/") and f not in root_links:
        report("WARN", f, "certificate is not in the root README table")


order = {"ERROR": 0, "WARN": 1}
for level, path, msg in sorted(findings, key=lambda x: (order[x[0]], x[1])):
    print(f"{level:5}  {path}  {msg}")
errors = sum(1 for x in findings if x[0] == "ERROR")
print(f"\n{errors} error(s), {len(findings) - errors} warning(s)")


# Inventory: one row per project, for the judgment pass in SKILL.md
def last_commit(path):
    return subprocess.check_output(["git", "log", "-1", "--format=%cs", "--", path], text=True).strip() or "—"


def status_line(readme):
    if readme not in TRACKED:
        return "—"
    for line in open(readme, encoding="utf-8", errors="replace"):
        m = re.match(r"\s*\*\*Status:?\*\*:?\s*(.+)", line)
        if m:
            s = m.group(1).strip()
            return s if len(s) <= 64 else s[:61] + "..."
    return "—"


header = ("Project", "README", "Status line", "Last commit", "Placeholder folders", "Files")
rows = []
for p in PROJECTS:
    readme = f"{p}/README.md"
    under = [x for x in FILES if x.startswith(p + "/")]
    folders = sum(1 for d in DIRS if d.startswith(p + "/"))
    placeholders = sum(
        1 for x in under
        if x.endswith(".gitkeep") and not any(y != x and y.startswith(os.path.dirname(x) + "/") for y in under)
    )
    files = sum(1 for x in under if not x.endswith(".gitkeep"))
    if readme not in TRACKED:
        r = "MISSING"
    else:
        n = nonblank(readme)
        r = "EMPTY" if n == 0 else f"{n} lines"
    rows.append((p[len("Projects/"):], r, status_line(readme), last_commit(p), f"{placeholders}/{folders}", str(files)))

print(f"\nINVENTORY  ({len(rows)} projects; the judgment pass gives every row a verdict)")
widths = [max(len(r[i]) for r in rows + [header]) for i in range(len(header))]
for r in [header] + rows:
    print("  ".join(c.ljust(w) for c, w in zip(r, widths)).rstrip())

sys.exit(1 if errors else 0)
