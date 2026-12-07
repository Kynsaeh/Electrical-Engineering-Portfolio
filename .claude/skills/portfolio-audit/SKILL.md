---
name: portfolio-audit
description: Audit this portfolio repo for consistency, writing and presentation before employers see it — broken links and paths, folder-naming breaks, missing or empty READMEs, stale status lines, layout drift, spelling and grammar, the house style (Oxford spelling, sentence-case headings, product names, metric units), formatting, and pages with no pictures. Use when asked to audit, tidy, organize, proofread, polish, or check the repo for errors or inconsistencies.
disable-model-invocation: true
---

This repo is a public portfolio: an employer should land on the root `README.md` and reach any project, and understand what it is, within two clicks. Every page should read as carefully as the engineering behind it. The root `README.md` is the single source of truth for layout, folder naming and units; the house style below is the source of truth for writing. Read both first and judge everything against them.

The other audits: `/portfolio-risk-audit` for things that should not be public, and `/portfolio-third-party-audit` for other people's content and licenses.

## House style

Every page follows these rules. They were taken from what most of the repo already did, so bringing a page in line is a fix, not a decision. Change a rule only when the owner asks, and then update `check.py` (`VARIANTS`, `BRANDS`) to match.

- **Spelling:** Oxford spelling, which is British spelling with -ize endings. `colour`, `centre`, `grey`, `behaviour`, `catalogue`, `labelled`, `modelled`, `tyre`, `millimetre`, `aluminium`, `fibre`, `analyse`, `defence`; but `organize`, `optimize`, `characterize`, `initialize`.
- **Headings:** sentence case. Capitalize the first word and names only: `## Repository layout`, not `## Repository Layout`. One `#` title per page, at the top, and heading levels step down one at a time.
- **Names:** products and companies are spelled the way their makers spell them: `Aozora`, `SolidWorks`, `GitHub`, `KiCad`, `PlatformIO`, `MATLAB`, `LTspice`, `Wi-Fi`. All capitals in a logo or label is a style, not a misspelling.
- **Units:** SI, as the root README says. An imperial value gets its metric value beside it; keep the original when it names a marking on a part, such as a dial: `120 MPH (193 km/h)`.

## 1. Run the mechanical checks

```
python .claude/skills/portfolio-audit/check.py
```

It covers tracked files only and prints two things:

- **Findings**, as ERROR/WARN lines. The script already checks: links and backtick paths, folder naming, project READMEs (missing, empty, thin), the root README layout tree against the real folders, numbered-folder sequences, certificate files against the root table, Library parts (model + datasheet, listed in the Library README), STEP exports beside SolidWorks parts, table column counts, personal machine paths, and TODO/TBD markers. Do not re-derive any of these by hand; read the findings.

  For Markdown pages it also checks the writing: common misspellings, doubled words, the house style (spelling, product names, Title Case headings, imperial units with no metric value beside them), headings that skip a level or are empty, a page with more than one `#` title or a README without one, code blocks that never close (an ERROR: the rest of the page renders as code), and images without alt text or over 5 MB. Pages a tool generates (they say "don't edit by hand"), third-party pages and tool template trees are skipped; fix a generated page's wording in its generator.
- **An inventory**, one row per project: README size, Status line, last commit, placeholder folders (`.gitkeep`-only) out of total folders, file count, and images on the README. Every project in the repo is a row, so this is the checklist for step 2.

Done when you have both. Paths under `Handoffs/` are dated history and are skipped on purpose.

## 2. Judgment checks

Walk the inventory top to bottom. For each row, open the project's README (and `CONTEXT.md` where one exists) and give a verdict on every item below. Do not judge a row from the inventory alone, and do not skip rows that look fine. Then give the Writing and Presentation verdicts to the pages outside the inventory: the root `README.md` first (every employer sees it), then `Library/README.md`, the design guides, and the other pages the root README links to. Done when every row and every one of those pages has a verdict.

- **Status truth.** Every status line, "current stage", and build log matches the newest evidence (stage `CONTEXT.md` Status blocks, dated handoffs, sketch folder versions). The Black Moon program README (`Wingho-Concordia-II-Black-Moon-EV-Conversion/README.md`), `ESP32-S3-Relay-6CH/README.md` and `CONTEXT.md` must agree. A row whose last commit is recent but whose Status line is old is the first thing to check.
- **Navigability.** Each project README says what it is, what is built, and what is next, in the first screen. A row with a short README and a high file count means good work is hiding behind a thin page; flag it.
- **Placeholders.** Folders are created ahead of the work (root README), so a high placeholder count is fine when the README says the project is planned. It is a finding when the README is empty, or claims progress the folders do not show.
- **Academic work matches the tracked folders.** Docs describe exactly the folders `Academic-Work/` holds.
- **Writing.** Read the README in full, the way an employer would. Spelling, grammar and punctuation are correct; sentences are short and say one thing; a term means the same thing everywhere (one name per part, signal or subsystem); numbers carry units; dates are in one format; abbreviations are spelled out the first time. The script knows only a list of common misspellings and the house-style word families, so this read is the real proofread; it also catches two-word Title Case headings, which the script cannot tell apart from names.
- **Presentation.** The first screen opens with a `#` title, one sentence on what the project is, and its status. Sections come in a sensible order and use the same names across projects (`Status`, `What's built`, `Next steps`, not three spellings of each). Tables, lists and code blocks render cleanly (preview the page if unsure). A page with an Images count of 0 is a finding when the project has photos, renders, schematics or screenshots in its folders: pictures are what an employer looks at first, and a short GIF or video of the hardware working shows more than a paragraph can. Placeholders, TODOs, personal machine paths and half-finished sentences read as unfinished. A TBD spec table in a scoping project is honest; a TODO in a finished project's README is not.

## 3. Fix

Fix on your own: broken or mis-cased paths, stale status lines where the evidence is in the repo, redundant `.gitkeep` files, table formatting, README trees and tables that drift from the real folders (layout tree, certifications table, Library README).

Also fix the writing on your own: misspellings, doubled words, grammar and punctuation that do not change the meaning, heading levels, unclosed code blocks, alt text that describes what the image shows, and everything that breaks the house style (spelling, heading case, product names, a metric value beside each imperial one). Change prose only: not code, file or folder names, link targets, or a label quoted exactly from someone else's document. Keep the owner's voice; correct, do not rewrite.

Ask the user first for:
- **Renames or moves, including renumbering.** SolidWorks assemblies resolve parts by absolute path, so a folder rename can break them; list the affected `.SLDASM` files when proposing one. A gap in a numbered sequence can be deliberate (a retired subsystem kept out of the sequence on purpose).
- **Writing a project description.** Draft from the files present and ask the user to confirm it; never invent results, specs, or dates.
- **Rewording or restructuring a page** beyond a correction: a new opening sentence, reordered sections, cut content. Show the before and after.
- **Adding files the conventions call for** (a STEP export, a datasheet, a 3D model) **or pictures** (a photo, a render, a GIF of the hardware working). The user has to produce these; list what is missing and where, and what in the project folder could go there.
- **Changing a convention**, in the root README or the house style.
- **Anything touching git history** or requiring a push.

Re-run `check.py` after fixing; done when every remaining finding is either fixed or on the ask-the-user list.

## 4. Report

Three short lists: fixed, needs a decision (with a recommendation each), needs the user's content. List writing fixes by page, with a count, not every word. Leave changes uncommitted unless the user asks for a commit.
