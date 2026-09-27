"""Pair every SolidWorks part and assembly with its STEP export.

Run from anywhere inside the repo:
    python .claude/skills/cad-export-check/check_exports.py [PATH ...]

With no PATH it checks the project folders in DEFAULT_SCOPE; practice work
(Sandbox, CSWP, Global-Assets libraries) is left out because nobody downloads
it. Pass one or more paths to check those instead.

A STEP export counts when it has the same file name (case-insensitive) and sits
in the same folder or anywhere under the same `Mechanical/` folder. Tracked files only.
Exit code is 1 when any part is missing its export, 0 otherwise.
"""
import os
import subprocess
import sys

ROOT = subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).strip()
os.chdir(ROOT)

DEFAULT_SCOPE = [
    "Projects/Professional-Projects",
    "Projects/Personal-Builds/01-Projects",
]
SOURCE_EXT = {".sldprt": "part", ".sldasm": "assembly"}
EXPORT_EXT = {".step", ".stp"}

scope = [p.replace("\\", "/").rstrip("/") for p in sys.argv[1:]] or DEFAULT_SCOPE
files = subprocess.check_output(["git", "ls-files", "--", *scope], text=True, encoding="utf-8").splitlines()
modified = set(subprocess.check_output(["git", "ls-files", "-m", "--", *scope], text=True, encoding="utf-8").splitlines())

# Staged but uncommitted moves have no history at the new path; look it up at the old one.
_status = subprocess.check_output(["git", "diff", "--cached", "-M", "-z", "--name-status"], text=True, encoding="utf-8").split("\0")
renamed_from, i = {}, 0
while i < len(_status) - 1:
    if _status[i].startswith(("R", "C")):
        renamed_from[_status[i + 2]] = _status[i + 1]
        i += 3
    else:
        i += 2


def split(f):
    d, name = os.path.split(f)
    stem, ext = os.path.splitext(name)
    return d, stem.lower(), ext.lower()


def group(d):
    """The folder an export may live in: the nearest Mechanical/ ancestor, else the file's own folder."""
    parts = d.split("/")
    for i in range(len(parts) - 1, -1, -1):
        if parts[i] == "Mechanical":
            return "/".join(parts[: i + 1])
    return d


def changed_at(f):
    """Last change time: file mtime if edited but uncommitted, else last commit time."""
    if f in modified:
        return os.path.getmtime(f)
    out = subprocess.check_output(["git", "log", "-1", "--format=%ct", "--", renamed_from.get(f, f)], text=True).strip()
    return int(out) if out else os.path.getmtime(f)


sources, exports = {}, {}
for f in files:
    d, stem, ext = split(f)
    if ext in SOURCE_EXT:
        sources.setdefault((group(d), stem), []).append(f)
    elif ext in EXPORT_EXT:
        exports.setdefault((group(d), stem), []).append(f)

findings = []
for key, srcs in sorted(sources.items()):
    for src in srcs:
        kind = SOURCE_EXT[split(src)[2]]
        if key not in exports:
            # Assemblies are often shared as their parts; a missing assembly export is a nudge, not a gap.
            findings.append(("MISSING" if kind == "part" else "INFO", src, f"{kind} has no STEP export"))
            continue
        for exp in exports[key]:
            if changed_at(exp) < changed_at(src):
                findings.append(("STALE", exp, f"older than its source {os.path.basename(src)}"))
for key, exps in sorted(exports.items()):
    if key not in sources:
        for exp in exps:
            findings.append(("INFO", exp, "STEP with no tracked SolidWorks source (imported, or source not committed?)"))

order = {"MISSING": 0, "STALE": 1, "INFO": 2}
for level, path, msg in sorted(findings, key=lambda x: (order[x[0]], x[1])):
    print(f"{level:7}  {path}  {msg}")
count = {k: sum(1 for x in findings if x[0] == k) for k in order}
n_src = sum(len(v) for v in sources.values())
print(f"\n{n_src} SolidWorks file(s) checked: {count['MISSING']} missing, {count['STALE']} stale, {count['INFO']} info")
sys.exit(1 if count["MISSING"] else 0)
