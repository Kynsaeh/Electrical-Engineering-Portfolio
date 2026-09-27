---
name: project-writeup
description: Rewrite a project's README as an employer-facing write-up (problem, approach, results, evidence), drawn only from what is in the repo.
argument-hint: "Project folder, e.g. Projects/Professional-Projects/Blackmoon"
disable-model-invocation: true
---

Turn one project's `README.md` into a write-up a hiring manager can read in two minutes and come away knowing what the problem was, what the user did about it, and what came out of it. The target is a project folder: the user's argument, or the one this session has been working in. If neither is clear, ask.

## 1. Gather evidence

Read everything in the project that says what was actually done, newest first:

- The current `README.md`, and any `CONTEXT.md` files (Blackmoon stages have a Status block in each).
- `Handoffs/` and `Shared/Decisions/`, if present. They are the best record of what was verified and why choices were made.
- `Docs/`: calculations, BOMs, test notes.
- `Electrical/`, `Mechanical/`, `Firmware/` and `Manufacturing/`: what exists, which revision is newest, whether STEP exports exist. Read the firmware header comments and version strings.
- `Media/`: photos and renders you can embed.
- `git log --follow` on the project folder for dates and the order of work.

Done when you can state, with a file path for each: the problem, the constraints, what was built, what was tested, and what is still open.

## 2. Draft

Keep the house style of the existing READMEs (see `Projects/Personal-Builds/01-Projects/CAN-Gateway/README.md`): an H1 title, one plain-language summary sentence, a hero image or the `<!-- HERO PHOTO: ... -->` placeholder, a **Status:** line, then sections. Use the sections that have evidence and drop the rest:

1. **Overview**: the problem and why it matters, in terms a non-specialist follows. End with a **Skills demonstrated:** line.
2. **Constraints**: space, current, temperature, budget, vehicle-specific limits.
3. **Design**: the approach and the key decisions, each with its reason. Link calculations and decision records rather than copying them.
4. **Build and test**: what was made and how it was verified. Mark each result as verified on hardware, bench-tested, or simulated/planned.
5. **Results**: numbers where the repo has them (measured current, fit, print count, bus rate), and photos.
6. **What's next**: open work, in order.
7. **Files**: a short table linking the key CAD, firmware, and docs.

Rules:
- **Never invent** results, specs, dates, part numbers, or measurements. Where the story needs a fact the repo lacks, put a visible `<!-- NEED: ... -->` comment and add it to the question list.
- Credit the user's own work plainly; do not inflate a bench test into a vehicle test.
- Keep existing links and anchors working. Link to real files only; the portfolio-audit checker flags broken ones.
- No personal machine paths, emails, or secrets.
- Blackmoon keeps its stage layout; the program README, `ESP32-S3-Relay-6CH/README.md` and `CONTEXT.md` must still agree afterwards.

## 3. Review with the user

Show the draft as a diff against the current README, followed by the list of `NEED` questions. Apply their answers, remove each resolved `NEED` comment, and run:

```
python .claude/skills/portfolio-audit/check.py
```

Done when the checker reports no new ERRORs for the project and the only `NEED` comments left are ones the user chose to leave. Leave changes uncommitted unless the user asks for a commit.
