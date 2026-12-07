"""Mechanical consistency and writing checks for the portfolio repo.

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
# opendbc and model3dbc are the upstream projects' own names ("brand names keep their spelling").
NAME_EXCEPTIONS = re.compile(r"^(src|blackmoon_[a-z0-9_]+|360training|opendbc|model3dbc)$")
# Whole trees whose folder names a tool dictates (root README, "Folder naming").
NAME_EXEMPT_TREES = (
    "Projects/Academic-Work/IEEE-PCB-Workshop/Component_Library/",   # Altium library path the project resolves by name
    "Projects/Personal-Builds/00-Sandbox/Qt/HelloUser/",             # Qt Creator project folders
    "Projects/Personal-Builds/00-Sandbox/Renesas/",                  # Renesas FSP project folders (ra/, ra_gen/, ...)
)
WORD = r"([0-9]+[A-Za-z]*|[A-Z][a-z0-9]*|[A-Z0-9]{2,}[a-z]?|SolidWorks|MathWorks|xTool|3D)"
FOLDER_NAME = re.compile(rf"^{WORD}(-({WORD}|and))*$")  # joining words stay lowercase
# Library/README.md names each part folder `<part number>_<description>`. A part number keeps its
# maker's spelling, hyphens and family letters included: BZX84Cx-Q1, ESP32-S3-WROOM-1, SMBJ-Q.
PART_FOLDER = re.compile(rf"^[0-9A-Z][0-9A-Za-z-]*_{WORD}(-({WORD}|and))*$")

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


# 12. Writing and presentation: spelling, doubled words, brand names, spelling that
#     switches between variants, heading structure and style, code blocks that never
#     close, images, and imperial units (root README, "Units"). Pages a tool generates
#     are skipped; their wording is fixed in the generator, not the page. So are
#     third-party pages (a LICENSE file above them) and tool template trees.
LICENSED = {os.path.dirname(f) for f in FILES if re.search(r"(?i)(^|/)licen[cs]e(\.\w+)?$", f) and "/" in f}
GENERATED = re.compile(r"(?i)edit (it )?by hand|do not edit|auto-?generated|generated by")
TYPOS = dict(x.split(":") for x in (
    "teh:the recieve:receive recieved:received reciever:receiver seperate:separate seperately:separately "
    "seperator:separator definately:definitely occured:occurred occurence:occurrence untill:until wich:which "
    "accomodate:accommodate enviroment:environment enviornment:environment compatable:compatible guage:gauge "
    "acheive:achieve begining:beginning existance:existence independant:independent neccessary:necessary "
    "necesary:necessary publically:publicly refered:referred succesful:successful sucessful:successful "
    "sucess:success tommorow:tomorrow truely:truly wierd:weird lenght:length heigth:height widht:width "
    "thier:their recomend:recommend recommand:recommend arguement:argument commited:committed comming:coming "
    "equiptment:equipment foward:forward grammer:grammar garantee:guarantee happend:happened "
    "immediatly:immediately knowlege:knowledge maintainance:maintenance maintenence:maintenance "
    "noticable:noticeable occassion:occasion paralell:parallel parralel:parallel prefered:preferred "
    "priviledge:privilege relevent:relevant resistence:resistance similiar:similar temperture:temperature "
    "tempature:temperature threshhold:threshold transfered:transferred visable:visible alot:a-lot "
    "aswell:as-well eachother:each-other everytime:every-time atleast:at-least capaciter:capacitor "
    "capacitator:capacitor transistion:transition conector:connector connecter:connector conection:connection "
    "voltge:voltage volatge:voltage ciruit:circuit circut:circuit frequncy:frequency frequecy:frequency "
    "transmiter:transmitter microcontoller:microcontroller oscilator:oscillator oscillater:oscillator "
    "thermister:thermistor inducter:inductor regulater:regulator insulater:insulator cowel:cowl").split())
# Product and company names spelled as their owners spell them (all capitals is a style, not a misspelling).
BRANDS = {b.lower(): b for b in "Aozora SolidWorks GitHub KiCad PlatformIO JavaScript YouTube LinkedIn MATLAB "
                                "LTspice PowerShell FreeRTOS MathWorks".split()}
BRANDS["wifi"] = "Wi-Fi"
# Writing convention (SKILL.md, "House style"): Oxford spelling, British with -ize endings,
# chosen because most of the repo already wrote it that way. Each family is (pattern, the
# substring that marks the British form, the spelling the house style wants). Only the
# ize/ise stems listed here switch; "advise" and "exercise" are -ise everywhere.
IZE = "organiz|optimiz|minimiz|maximiz|recogniz|finaliz|customiz|utiliz|standardiz|summariz|prioritiz|visualiz|" \
      "normaliz|characteriz|realiz|digitiz|synchroniz|serializ|initializ|authoriz|categoriz|emphasiz|specializ|stabiliz"
VARIANTS = {
    "color / colour": (r"colou?r(?:s|ed|ing)?", "colour", "colour"),
    "center / centre": (r"cent(?:er|re)(?:s|ed|ing)?|centred|centring", "centr", "centre"),
    "gray / grey": (r"gr[ae]y", "grey", "grey"),
    "aluminum / aluminium": (r"alumini?um", "aluminium", "aluminium"),
    "fiber / fibre": (r"fib(?:er|re)s?", "fibre", "fibre"),
    "behavior / behaviour": (r"behaviou?rs?", "behaviour", "behaviour"),
    "catalog / catalogue": (r"catalog(?:ue)?(?:s|ed|ued)?", "catalogue", "catalogue"),
    "tire / tyre": (r"t[iy]res?", "tyre", "tyre"),
    "defense / defence": (r"defen[cs]e", "defence", "defence"),
    "analyze / analyse": (r"analy[zs](?:e|ed|ing|er|ers)", "analys", "analyse"),
    "-ize / -ise": (rf"(?:{IZE.replace('z', '[zs]')})(?:e|ed|es|ing|ation|ations|er|ers)", None, "-ize, as in organize"),
    "labeled / labelled": (r"label(?:l?ed|l?ing)", "labell", "labelled"),
    "modeled / modelled": (r"model(?:l?ed|l?ing)", "modell", "modelled"),
    "millimeter / millimetre": (r"(?:milli|centi|kilo)met(?:er|re)s?", "metre", "millimetre"),
}
WORD_TOKEN = re.compile(r"(?<![\w./\\@-])[A-Za-z][A-Za-z']*(?![\w/\\@-]|\.\w)")  # skips paths, file names, domains
IMPERIAL = re.compile(r"(?i)(?<![\w.])\d+(?:[.,/]\d+)?\s?(?:inch(?:es)?|in\.|ft|feet|foot|lbs?|pounds?|oz|ounces?"
                      r"|°\s?F|deg\.? F|psi|mph|gallons?|gal|yards?|miles?)(?!\w)")
METRIC = re.compile(r"(?<![\w.])\d+(?:[.,]\d+)?\s?(?:mm|cm|m|km|kg|g|N·?m|Nm|°\s?C|kPa|MPa|bar|L|mL|km/h|kph|mm²)(?!\w)", re.I)
SMALL_WORDS = set("a an the and or of in on to for with by at from vs per into as but nor via is are be its it".split())
IMAGE = re.compile(r"!\[([^\]]*)\]\(([^)\s]+)[^)]*\)|<img\b([^>]*)>", re.I)


def times(n):
    return f"{n} time{'s' * (n != 1)}"


def heading_style(text):
    """'title' when every word that could be lowercase is capitalized, 'sentence' when none
    is, None when it cannot tell (fewer than two such words; names and acronyms are skipped)."""
    words = [w for w in re.findall(r"[A-Za-z][A-Za-z'’]*", text)[1:]
             if w.lower() not in SMALL_WORDS and not (w.isupper() or re.search(r"[a-z][A-Z]", w))]
    if len(words) < 2:
        return None
    if all(w[0].isupper() for w in words):
        return "title"
    return "sentence" if all(w[0].islower() for w in words) else None


def writing_pages():
    for f in FILES:
        if not f.lower().endswith(".md") or f.startswith(NOT_LINKED) or any(h in "/" + f for h in HISTORICAL):
            continue
        if any(f.startswith(d + "/") for d in LICENSED):
            continue
        if any(f.startswith(t) and "/" in f[len(t):] for t in NAME_EXEMPT_TREES):
            continue
        text = strip_comments(open(f, encoding="utf-8", errors="replace").read())
        if GENERATED.search(text[:1500]):
            continue
        yield f, text


variant_hits = defaultdict(lambda: defaultdict(list))  # family -> spelling -> [(file, line, word)]
brand_hits = defaultdict(list)                         # (file, word) -> [line]
style_hits = defaultdict(list)                         # style -> [(file, line)]
for f, text in writing_pages():
    fence, h1, last_level, units = 0, 0, 0, []
    first_heading = None
    for i, line in enumerate(text.splitlines(), 1):
        if re.match(r" {0,3}(```|~~~)", line):
            fence = 0 if fence else i
            continue
        if fence:
            continue
        s = re.sub(r"`[^`]*`", " CODE ", line)                 # inline code (a stand-in, so `## \`0x2F0\`` is not empty)
        s = re.sub(r"\]\([^)]*\)", "] ", s)                    # link targets
        s = re.sub(r"<[^>]+>|https?://\S+|\S+@\S+", " ", s)    # HTML, bare URLs, emails
        if m := re.match(r"(#{1,6})(\s+(.*?))?\s*#*\s*$", s):
            level, title = len(m.group(1)), (m.group(3) or "").strip()
            if first_heading is None:
                first_heading = level
            if not title:
                report("WARN", f"{f}:{i}", "empty heading")
            h1 += level == 1
            if last_level and level > last_level + 1:
                report("WARN", f"{f}:{i}", f"heading skips a level (H{last_level} to H{level})")
            last_level = level
            if level > 1 and (st := heading_style(title)):
                style_hits[st].append((f, i))
        for w in WORD_TOKEN.finditer(s):
            word = w.group(0).strip("'")
            if word.lower() in TYPOS:
                report("WARN", f"{f}:{i}", f"spelling: \"{word}\" (\"{TYPOS[word.lower()].replace('-', ' ')}\")")
            canonical = BRANDS.get(word.lower())
            if canonical and word != canonical and not word.isupper():
                brand_hits[(f, word)].append(i)
        for m in re.finditer(r"(?<![\w-])([A-Za-z]+)\s+(\1)(?![\w-])", s, re.I):
            if m.group(1)[1:] == m.group(2)[1:] and m.group(1).lower() not in ("that", "had", "is", "code"):
                report("WARN", f"{f}:{i}", f"doubled word: \"{m.group(0)}\"")
        for family, (pat, uk, _) in VARIANTS.items():
            for m in re.finditer(rf"(?i)(?<![\w-])(?:{pat})(?![\w-])", s):
                w = m.group(0).lower()
                if uk is None:
                    spelling = "wrong" if re.search(r"is(?:e|ed|es|ing|ation|ations|er|ers)$", w) else "right"
                else:
                    spelling = "right" if uk in w else "wrong"
                variant_hits[family][spelling].append((f, i, m.group(0)))
        if (m := IMPERIAL.search(s)) and not METRIC.search(s):
            units.append((i, m.group(0)))
        for m in IMAGE.finditer(line):
            if m.group(2):  # ![alt](src)
                alt, src = m.group(1), m.group(2)
            else:           # <img src="..." alt="...">
                a, s_ = re.search(r'alt="([^"]*)"', m.group(3)), re.search(r'src="([^"]+)"', m.group(3))
                alt, src = (a.group(1) if a else ""), (s_.group(1) if s_ else "")
            if not alt.strip():
                report("WARN", f"{f}:{i}", "image without alt text (shown when it cannot load, and read aloud by screen readers)")
            local = norm(os.path.join(os.path.dirname(f), urllib.parse.unquote(src.split("#")[0])))
            if src and not re.match(r"https?:", src) and local in TRACKED and os.path.getsize(local) > 5_000_000:
                report("WARN", f"{f}:{i}", f"image is {os.path.getsize(local) / 1e6:.0f} MB; the page loads slowly on GitHub")
    if fence:
        report("ERROR", f"{f}:{fence}", "code block never closes, so the rest of the page renders as code")
    if f.endswith("README.md") and first_heading and first_heading != 1:
        report("WARN", f, "README does not open with a # title")
    if h1 > 1:
        report("WARN", f, f"{h1} top-level (#) headings; a page has one title")
    if units:
        where = f"{f}:{units[0][0]}" if len(units) == 1 else f"{f}:{units[0][0]}-{units[-1][0]}"
        report("WARN", where, f"imperial unit with no metric value beside it (\"{units[0][1]}\", {len(units)} "
               f"line{'s' * (len(units) > 1)}); "
               "the root README says metric everywhere")

for family, spellings in variant_hits.items():
    wrong = spellings.get("wrong")
    if not wrong:
        continue
    f, i, word = wrong[0]
    files = len({x[0] for x in wrong})
    report("WARN", f"{f}:{i}", f"spelling: \"{word.lower()}\" ({times(len(wrong))}, in {files} file{'s' * (files > 1)}); "
           f"the house style is Oxford spelling: {VARIANTS[family][2]}")
for (f, word), lines in sorted(brand_hits.items()):
    report("WARN", f"{f}:{lines[0]}", f"name: \"{word}\" is spelled \"{BRANDS[word.lower()]}\""
           + (f" ({len(lines)} lines)" if len(lines) > 1 else ""))
per_file = defaultdict(list)
for f, i in style_hits.get("title", []):
    per_file[f].append(i)
for f, lines in per_file.items():
    report("WARN", f"{f}:{lines[0]}", f"{len(lines)} heading(s) in Title Case; the house style is sentence case")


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


def images(readme):
    if readme not in TRACKED:
        return "—"
    # Hidden HTML comments often hold a placeholder for a future hero image; GitHub doesn't show it.
    return str(len(IMAGE.findall(strip_comments(open(readme, encoding="utf-8", errors="replace").read()))))


header = ("Project", "README", "Status line", "Last commit", "Placeholder folders", "Files", "Images")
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
    rows.append((p[len("Projects/"):], r, status_line(readme), last_commit(p), f"{placeholders}/{folders}", str(files),
                 images(readme)))

print(f"\nINVENTORY  ({len(rows)} projects; the judgment pass gives every row a verdict)")
widths = [max(len(r[i]) for r in rows + [header]) for i in range(len(header))]
for r in [header] + rows:
    print("  ".join(c.ljust(w) for c, w in zip(r, widths)).rstrip())

sys.exit(1 if errors else 0)
