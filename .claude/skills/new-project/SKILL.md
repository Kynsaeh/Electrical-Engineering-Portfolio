---
name: new-project
description: Create a new project folder in this portfolio with the standard layout (README, Docs, Electrical, Mechanical, Firmware, Manufacturing, Media) and link it from the root README.
argument-hint: "Project name, and whether it is Professional, Personal, or Academic"
disable-model-invocation: true
---

Set up a new project so it starts in the standard layout, and nobody has to decide where files go later.

## 1. Settle the name and location

From the user's arguments, work out:

- **Where it goes**: `Projects/Professional-Projects/`, `Projects/Personal-Builds/01-Projects/`, or `Projects/Academic-Work/`. A subsystem of an existing program (like the Porsche conversion) goes inside that program folder, with the next free number (`07-...`).
- **Folder name**: follow the folder-naming rules in the root `README.md`: hyphens between words, each word capitalized, `and` lowercase, acronyms and brand names keep their spelling. For example, "esp32 battery monitor" becomes `ESP32-Battery-Monitor`.
- **One-line summary** of what the project is.

Ask only for what the arguments leave out. Stop if the folder already exists. Done when you have the full path and summary and the user has confirmed them.

## 2. Create the layout

```
<Project-Name>/
├── README.md
├── Docs/            anything you write or calculate: notes, calculations, decisions, BOM, test results, project datasheets
├── Electrical/      schematics, wiring harnesses, PCBs (Altium): one subfolder per board or harness
├── Mechanical/      SolidWorks parts and assemblies with a STEP export beside each part: one subfolder per part or assembly
├── Firmware/        code that runs on the microcontroller (a PlatformIO project keeps its own src/ inside)
├── Manufacturing/   files sent out to get something made: Gerbers, drill files, STL/3MF, laser DXFs, harness cut lists
└── Media/           photos, renders, screenshots, videos
```

Create all six folders, each with an empty `.gitkeep` so git tracks it. Write `README.md` from `README-template.md` beside this file: fill in the title, summary and status, and leave the other placeholders for the user. Never invent specs or results.

Downloaded parts (McMaster models, connector models, vendor datasheets used by more than one project) go in the repo-root `Library/`, not in the project.

## 3. Link it

- Add the project to the tree and tables in the root `README.md` and in the parent program's README if there is one, matching the existing entries.
- Run `python .claude/skills/portfolio-audit/check.py` and fix any new finding for the project.

## 4. Report

Show the created tree and the README diffs. Leave everything uncommitted unless the user asks for a commit.
