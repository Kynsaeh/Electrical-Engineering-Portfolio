# FDM Design Rules

Rules for designing parts in this kit so they print cleanly and fit the first time. The **Starting values** are generic numbers for a 0.4 mm nozzle and are only a place to begin. The **Measured values** table is filled from the fit coupon (Module 00) and is the one every later part uses. When the two disagree, the measured value wins.

## Starting values

| Rule | Starting value | Why |
|------|----------------|-----|
| Minimum wall | 2 perimeters, about 0.8 mm; 1.2 mm where it carries load | Single perimeters split along the layer line |
| Overhang without support | up to 45 degrees from vertical | Beyond that the perimeter has nothing to sit on |
| Bridging | short spans only; chamfer or arch anything longer | Long bridges sag |
| Hole compensation | model holes about 0.2 to 0.4 mm larger than nominal | Perimeters pull inward on small holes |
| Clearance, loose fit | about 0.3 mm per side | Parts slide freely, used for the cradle pocket |
| Clearance, press fit | about 0.1 mm per side or less | Peg into pegboard, measured on the coupon |
| Snap-fit finger thickness | 1.5 to 2 mm, length at least 8 times thickness | Thinner breaks, shorter snaps too stiff |
| Heat-set insert bore | the insert maker's recommended size, straight bore, no taper | Taper lets the insert sit crooked |
| First layer | chamfer bottom edges by 0.5 mm | Removes the elephant's foot that spoils a fit |
| Layer orientation | lay the part so layers run along the load, not across it | Layer bonds are the weakest direction |
| Text | emboss at least 0.6 mm wide and 0.4 mm deep | Smaller than the nozzle does not print |

## Pegboard

Standard pegboard in North America uses holes nominally 1/4 inch (6.35 mm) on a 1 inch (25.4 mm) grid, in 1/8 inch (3.2 mm) or 1/4 inch (6.35 mm) thick board. Measure the actual board before trusting these: hole size varies between makers and with coating. Record the measurement below.

| Board property | Measured |
|----------------|----------|
| Hole diameter | |
| Hole pitch | |
| Board thickness | |
| Material and coating | |

## Measured values

Fill from the fit coupon. Every value here becomes a global variable in the parts that use it.

| Feature | Coupon result | Value used in parts |
|---------|---------------|---------------------|
| Peg diameter for a firm push fit in the pegboard | | |
| Hole compensation for a 3 mm shaft | | |
| Slot width for a label strip | | |
| Thinnest snap finger that survives ten cycles | | |
| Heat-set insert bore, as printed | | |

**Printer, nozzle, filament, layer height used:** record here when the coupon is printed.

## Print orientation per part

| Part | Orientation | Reason |
|------|-------------|--------|
| Bundle clip | Peg pointing up, jaw opening sideways | Keeps layers along the jaw so the lip flexes instead of snapping |
| Connector cradle | Pocket opening up | No supports in the pocket |
| Branch post | Standing on its base | Slots print clean; peg prints as a boss |
| Label flag | Flat on its back | Thin body, text face up |
| Spool holder end frame | Flat on its largest face | Strongest across the axle load |
