# Build Plan

Seven modules, built in order. Each one is a part the bench needs and a set of SolidWorks skills to practice. A module is done when its printed part passes the check listed under **Done when**, its files are in the repo, and the skill-map row is ticked.

Conventions for every module:

- Model in millimetres. Pegboard is specified in inches, so convert once into global variables and never type an inch value into a sketch.
- Every part gets a STEP export beside it (File > Save As > STEP AP214) so reviewers without SolidWorks can open it.
- Every part gets a drawing: three views, overall dimensions, the critical fit dimensions with tolerances, title block with revision.
- Print files go in `Manufacturing/` named `<Part>-rev<N>.3mf` so a reprint always matches a known revision.
- Record each print in the log at the bottom of this file.

---

## 00. Fit coupon

A small test plate that measures how this printer actually prints the features every later module depends on.

**Features on the coupon**
- A row of pegs for the pegboard hole, stepped in diameter around the nominal hole size.
- A row of holes stepped around a nominal 3 mm shaft, to find the hole compensation.
- A row of slots stepped in width, for the label flag and clip jaws.
- Two cantilever snap fingers at different thicknesses, to find the thinnest one that survives ten cycles.
- One boss for an M3 heat-set insert, at the insert maker's recommended hole size.

**SolidWorks practice**
- Global variables for every nominal size and the step increment.
- Equations so each step derives from the previous one.
- A configuration per nozzle size, so the coupon can be reprinted on a different printer later.

**Done when**
- The coupon is printed, each feature is checked with calipers and by hand, and the winning sizes are written into the **Measured values** table in `FDM-Design-Rules.md`.
- The printer, nozzle, filament and layer height are recorded in the README.

---

## 01. Bundle clip

A pegboard-mounted clip that holds a wire bundle at a fixed height above the board. One part, many sizes.

**Design**
- Push-in peg on the back, sized from the coupon.
- Open jaw on the front so a bundle can be dropped in and lifted out during routing. A snap lip keeps it in.
- Sizes for bundle diameters from a few wires up to a full trunk. Six sizes is a reasonable first family.

**SolidWorks practice**
- Design table driving jaw diameter, lip height and wall thickness across the size family.
- Fillets and draft so the part prints without supports.
- Mass properties to compare material use across sizes.

**Done when**
- Each size holds a bundle of its rated diameter without the peg working loose when the bundle is pulled sideways.
- The snap lip survives twenty open and close cycles on the smallest and largest size.

---

## 02. Connector cradle

A pegboard-mounted pocket that holds a Deutsch DT housing with the wire-entry face up and the mating face clear, so terminals can be pushed in while the housing is held.

**Design**
- Start from the TE Connectivity STEP model of each housing, stored in `Library/Parts/`.
- The pocket is the housing's outline plus the coupon's clearance, with a thumb notch to lift it out.
- One cradle per housing size in the DT family that Aozora stocks. Start with the sizes used on the Porsche 997 harness.

**SolidWorks practice**
- Importing and repairing a vendor STEP.
- Cavity or Combine (subtract) to cut the pocket from the housing body.
- Assembly with the housing inserted; Interference Detection to confirm clearance; Collision Detection while dragging the housing out of the pocket.

**Done when**
- The housing drops in and lifts out by hand with no force, and does not rattle.
- A terminal can be pushed fully into every cavity while the housing sits in the cradle.

---

## 03. Branch post

A post that marks where a branch leaves the trunk. Radial slots in the top hold the branch at a chosen angle while it is taped.

**Design**
- Peg on the bottom, cylindrical body, slots at the common breakout angles.
- An M3 heat-set insert in the top so a label plate or a second-level post can be screwed on.

**SolidWorks practice**
- Revolve for the body, circular pattern for the slots.
- Hole Wizard for the insert bore, with the insert maker's recommended size in a global variable.
- Chamfers for printability on the slot entries.

**Done when**
- A branch of the trunk's bundle size sits in each slot without slipping while being taped.
- The heat-set insert installs straight and an M3 screw holds a plate at finger-tight torque.

---

## 04. Label flag

A small clip-on holder for a printed wire label, so the label sits beside the bundle while the harness is built and can be moved to the finished wire afterwards.

**Design**
- Thin body with a slot sized from the coupon for a label strip.
- The project or harness name embossed on the back face.

**SolidWorks practice**
- Thin Feature extrude and Shell.
- Wrap or Emboss for text on a curved face.
- Split Line for a two-tone print if the printer supports it.

**Done when**
- A label strip slides in and stays put when the flag is turned upside down.
- The embossed text is legible on the print at the chosen layer height.

---

## 05. Spool holder

A desktop rack that holds several wire spools on a shared axle, so wire pulls off cleanly during a build.

**Design**
- Two printed end frames, a printed or purchased axle, and purchased hardware from `Library/Parts/`.
- Sized for the spool diameters and widths in stock. Measure the spools before modelling.

**SolidWorks practice**
- Sweep for the axle, loft for the end-frame profile.
- Bottom-up assembly with mates, using the Library hardware models.
- Exploded view and an assembly drawing with balloons and a BOM table.

**Done when**
- Loaded with every spool in stock, the rack does not tip when wire is pulled from the farthest spool.
- The BOM on the drawing matches the parts on the bench.

---

## 06. Formboard assembly

The whole kit placed on a pegboard for one real harness, so the layout can be checked in CAD before pegs go into the board.

**Design**
- A pegboard part with the hole grid as a sketch pattern, sized to the physical board.
- The harness drawing imported as a sketch picture on the board face.
- Fixtures placed from the sketch so moving the drawing moves the fixtures.

**SolidWorks practice**
- Layout sketch and top-down design.
- In-context references and the rules for keeping them from breaking.
- Hole pattern as a sketch-driven pattern.
- Large-assembly settings and Lightweight mode.

**Done when**
- The printed fixtures go into the board at the positions the assembly shows and the harness drawing lines up with them.
- One real harness has been built on it and the photo is in `Media/`.

---

## Print log

| Date | Module | Part and revision | Printer and filament | Result |
|------|--------|-------------------|----------------------|--------|
| | | | | |
