# Harness Formboard Kit

A set of 3D-printed pegboard fixtures for building wiring harnesses: bundle clips, connector cradles, branch posts, label flags and a spool holder, modelled in SolidWorks and printed in-house.

<!-- HERO PHOTO: the formboard with a harness laid out across the printed fixtures.
Replace with: ![Harness Formboard Kit](Media/hero.jpg) -->

**Status:** Planned. Module 00 (fit coupon) is first; no parts modelled yet.

---

## Overview

A harness is built flat on a formboard: a board with the drawing pinned to it and fixtures that hold connectors and wire bundles in position while the wires are routed, taped and loomed. Commercial formboard fixtures are sold per connector family at prices that only make sense for production lines. For the low-volume harness work Aozora targets, printed fixtures on standard pegboard do the same job for the cost of filament, and a new fixture for a new connector is a CAD change, not a purchase.

The project doubles as a structured SolidWorks course. Each module is a real part the bench needs, chosen so that together they cover the features a CSWP candidate is expected to know: configurations and design tables, imported vendor models, in-context assembly design, drawings with BOMs, and the fit tolerances that make a printed part work the first time. [`Docs/SolidWorks-Skill-Map.md`](Docs/SolidWorks-Skill-Map.md) lists which features each module teaches.

**Skills demonstrated:** SolidWorks part and assembly modelling, configurations and design tables, 2D drawings with BOM, design for FDM printing, fit and tolerance testing, harness build fixturing.

## Design

**Mounting.** Every fixture mounts to standard pegboard with a push-in peg sized from the fit coupon, so fixtures can be moved as a harness layout changes. No screws into the board.

**Modules, in build order.** Each one depends on the fit numbers from Module 00.

| # | Module | What it does | Key SolidWorks topics |
|---|--------|--------------|-----------------------|
| 00 | Fit coupon | Test print that measures peg, hole and snap clearances on this printer | Configurations, global variables, equations |
| 01 | Bundle clip | Holds a wire bundle at a set height; one family of sizes | Design table, fillets, draft, snap-fit |
| 02 | Connector cradle | Holds a Deutsch DT housing with its mating face clear for pinning | Imported vendor STEP, cavity and combine, interference check |
| 03 | Branch post | Marks a breakout; radial slots set the branch angle | Revolve, circular pattern, Hole Wizard, heat-set insert boss |
| 04 | Label flag | Holds a printed wire label beside the bundle | Thin feature, shell, wrap and emboss |
| 05 | Spool holder | Desktop rack for wire spools | Sweep, loft, multi-part assembly, exploded view, drawing with BOM |
| 06 | Formboard assembly | Pegboard with every fixture placed for one real harness | Layout sketch, top-down design, in-context references |

**Print rules.** Wall thickness, overhang limits, hole compensation and layer orientation follow [`Docs/FDM-Design-Rules.md`](Docs/FDM-Design-Rules.md). The starting values there are generic and are replaced by measured values from the fit coupon.

**Deliverables per module.** A `.SLDPRT` or `.SLDASM` with a STEP export beside it in `Mechanical/`, a dimensioned drawing PDF, and the STL or 3MF in `Manufacturing/`. The full plan, including what counts as done for each module, is in [`Docs/Build-Plan.md`](Docs/Build-Plan.md).

## Build and test

Nothing printed yet. Each module is accepted when the printed part passes its check in the build plan: the coupon's clearances are measured and recorded, a clip holds its bundle size without the peg loosening, a cradle accepts and releases its connector by hand, and so on.

**Printer and filament:** record the printer model, nozzle size, filament type and layer height here after the first coupon print. Every later fit number depends on them.

## What's next

- Model the fit coupon (Module 00), print it, and record the measured clearances in `Docs/FDM-Design-Rules.md`.
- Pull the Deutsch DT housing STEP models from TE Connectivity into `Library/Parts/` for Module 02.
- Pick the first real harness to lay out in Module 06.

## Files

| Folder | Contents |
|--------|----------|
| [`Docs/`](Docs) | Build plan, SolidWorks skill map, FDM design rules, measured fit data |
| [`Electrical/`](Electrical) | Not used; fixtures only |
| [`Mechanical/`](Mechanical) | One subfolder per module: SolidWorks parts, assemblies, drawings and STEP exports |
| [`Firmware/`](Firmware) | Not used |
| [`Manufacturing/`](Manufacturing) | STL and 3MF print files, one per released part revision |
| [`Media/`](Media) | Photos of printed parts and the loaded formboard |
