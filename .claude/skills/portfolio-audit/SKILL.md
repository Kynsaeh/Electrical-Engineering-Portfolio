---
name: portfolio-audit
description: Audit this portfolio repo for inconsistencies before employers see it — broken links and paths, folder-naming breaks, missing or empty READMEs, stale status lines, layout drift. Use when asked to audit, tidy, organize, or check the repo for errors or inconsistencies.
disable-model-invocation: true
---

This repo is a public portfolio: an employer should land on the root `README.md` and reach any project, and understand what it is, within two clicks. The root `README.md` is the single source of truth for layout and folder naming; read it first and judge everything against it.

## 1. Run the mechanical checks

```
python .claude/skills/portfolio-audit/check.py
```

It covers tracked files only and prints two things:

- **Findings**, as ERROR/WARN lines. The script already checks: links and backtick paths, folder naming, project READMEs (missing, empty, thin), the root README layout tree against the real folders, numbered-folder sequences, certificate files against the root table, Library parts (model + datasheet, listed in the Library README), STEP exports beside SolidWorks parts, table column counts, personal machine paths, and TODO/TBD markers. Do not re-derive any of these by hand; read the findings.
- **An inventory**, one row per project: README size, Status line, last commit, placeholder folders (`.gitkeep`-only) out of total folders, and file count. Every project in the repo is a row, so this is the checklist for step 2.

Done when you have both. Paths under `Handoffs/` are dated history and are skipped on purpose.

## 2. Judgment checks

Walk the inventory top to bottom. For each row, open the project's README (and `CONTEXT.md` where one exists) and give a verdict on every item below. Do not judge a row from the inventory alone, and do not skip rows that look fine. Done when every row has a verdict.

- **Status truth.** Every status line, "current stage", and build log matches the newest evidence (stage `CONTEXT.md` Status blocks, dated handoffs, sketch folder versions). The Black Moon program README (`Wingho-Concordia-II-Black-Moon-EV-Conversion/README.md`), `ESP32-S3-Relay-6CH/README.md` and `CONTEXT.md` must agree. A row whose last commit is recent but whose Status line is old is the first thing to check.
- **Navigability.** Each project README says what it is, what is built, and what is next, in the first screen. A row with a short README and a high file count means good work is hiding behind a thin page; flag it.
- **Placeholders.** Folders are created ahead of the work (root README), so a high placeholder count is fine when the README says the project is planned. It is a finding when the README is empty, or claims progress the folders do not show.
- **Presentation.** Placeholders, TODOs, personal machine paths, and half-finished sentences read as unfinished to an employer. A TBD spec table in a scoping project is honest; a TODO in a finished project's README is not.
- **Academic work matches the tracked folders.** Docs describe exactly the folders `Academic-Work/` holds.

## 3. Fix

Fix on your own: broken or mis-cased paths, stale status lines where the evidence is in the repo, redundant `.gitkeep` files, table formatting, README trees and tables that drift from the real folders (layout tree, certifications table, Library README).

Ask the user first for:
- **Renames or moves, including renumbering.** SolidWorks assemblies resolve parts by absolute path, so a folder rename can break them; list the affected `.SLDASM` files when proposing one. A gap in a numbered sequence can be deliberate (a retired subsystem kept out of the sequence on purpose).
- **Writing a project description.** Draft from the files present and ask the user to confirm it; never invent results, specs, or dates.
- **Adding files the conventions call for** (a STEP export, a datasheet, a 3D model). The user has to produce these; list what is missing and where.
- **Changing a convention** in the root README.
- **Anything touching git history** or requiring a push.

Re-run `check.py` after fixing; done when every remaining finding is either fixed or on the ask-the-user list.

## 4. Report

Three short lists: fixed, needs a decision (with a recommendation each), needs the user's content. Leave changes uncommitted unless the user asks for a commit.
