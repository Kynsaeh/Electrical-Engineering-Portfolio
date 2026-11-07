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

It covers tracked files only. Done when you have its full ERROR/WARN list. Paths under `Handoffs/` are dated history and are skipped on purpose.

## 2. Judgment checks

Walk every item; done when each has a verdict.

- **Status truth.** Every status line, "current stage", and build log matches the newest evidence (stage `CONTEXT.md` Status blocks, dated handoffs, sketch folder versions). The Black Moon program README (`Wingho-Concordia-II-Black-Moon-EV-Conversion/README.md`), `ESP32-S3-Relay-6CH/README.md` and `CONTEXT.md` must agree.
- **Map truth.** The directory trees in the root and `Library` READMEs match the real folders; every tracked top-level project appears in them.
- **Numbered folders.** Where sibling folders carry a number prefix (`00-Sandbox`, `01-High-Voltage-Battery-Pack`, `Stages/02-CAN-Truth`), the numbers run in order from `00` or `01` with no gaps and no repeats. A gap usually means a folder was removed or renamed without renumbering the rest. Ask before renumbering: it is a rename, and a gap can be deliberate (a retired subsystem kept out of the sequence on purpose).
- **Certifications.** Every PDF in `Certifications/` has a row in the root README table, and every row links a real file.
- **Navigability.** Each project README says what it is, what is built, and what is next, in the first screen. Flag any project whose best work sits behind an empty or thin README.
- **Presentation.** Placeholders, TODOs, personal machine paths, and half-finished sentences read as unfinished to an employer.
- **Academic work matches the tracked folders.** Docs describe exactly the folders `Academic-Work/` holds.

## 3. Fix

Fix on your own: broken or mis-cased paths, stale status lines where the evidence is in the repo, redundant `.gitkeep` files, table formatting, README trees that drift from the real folders.

Ask the user first for:
- **Renames or moves.** SolidWorks assemblies resolve parts by absolute path, so a folder rename can break them; list the affected `.SLDASM` files when proposing one.
- **Writing a project description.** Draft from the files present and ask the user to confirm it; never invent results, specs, or dates.
- **Changing a convention** in the root README.
- **Anything touching git history** or requiring a push.

Re-run `check.py` after fixing; done when every remaining finding is either fixed or on the ask-the-user list.

## 4. Report

Three short lists: fixed, needs a decision (with a recommendation each), needs the user's content. Leave changes uncommitted unless the user asks for a commit.
