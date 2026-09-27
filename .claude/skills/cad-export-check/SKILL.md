---
name: cad-export-check
description: Check that every SolidWorks part in the portfolio has an up-to-date STEP export, so reviewers without SolidWorks can open the models.
argument-hint: "Optional folder(s) to check instead of the default project folders"
disable-model-invocation: true
---

Most people who look at this portfolio do not have SolidWorks. A `.SLDPRT` with no `.STEP` beside it is a model they cannot open, and a `.STEP` older than its part shows them an old revision. Exporting needs SolidWorks, so this skill finds the gaps and hands the user an export list; it never creates or edits CAD files.

## 1. Run the check

```
python .claude/skills/cad-export-check/check_exports.py [PATH ...]
```

Pass the user's arguments as `PATH`s if they gave any. With none it checks `Projects/Professional-Projects` and `Projects/Personal-Builds/01-Projects`; practice work (Sandbox, CSWP, `Global-Assets` libraries) is skipped on purpose.

It reports:
- **MISSING**: a part with no STEP of the same name in its folder or anywhere under the same `Mechanical/` folder.
- **STALE**: a STEP last changed before its part. Timestamps come from the last commit, or the file time for uncommitted edits, so a part that was only renamed or re-committed can show up here; check `git log` for the part before calling it stale.
- **INFO**: an assembly with no STEP (usually fine, since its parts are exported), or a STEP with no tracked SolidWorks source (a vendor model, or a part that was never committed).

## 2. Sort each finding

Not every MISSING needs an export. For each one, decide which of these it is:

- **Export it**: the part is a current design an employer would want to open.
- **Superseded draft**: an older revision or a test piece (names like `rev1`, `OG`, `test`, or a lower version number beside a newer exported one). Recommend moving it to `03-Archive/` or deleting it rather than exporting it. Moving and deleting are the user's call, and SolidWorks assemblies find parts by absolute path, so name any `.SLDASM` in the same folder that might reference it.
- **Source missing**: for a STEP with no source, ask whether the `.SLDPRT` exists on the user's machine and should be committed, or whether the STEP came from a vendor and is fine as it is.

## 3. Report

Give the user one list per action. The export list shows each part path and the target STEP file name (same name, `.STEP`, same folder). Remind them of the SolidWorks steps: **File > Save As > STEP AP214 (*.step)**. For an assembly, also choose to export it as one file.

After the user exports, run the script again. The skill is done when every MISSING and STALE finding is either exported or has a decision from the user.
