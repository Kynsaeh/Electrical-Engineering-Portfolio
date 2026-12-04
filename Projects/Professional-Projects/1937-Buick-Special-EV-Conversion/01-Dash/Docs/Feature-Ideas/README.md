# Dash: feature ideas

Dash features proposed on 2026-12-04 that keep the original look: each uses only what the
dash already has (the four needles, the speedometer head, the BRIGHT LIGHTS lamp, the panel
lights and the clicker), adds nothing visible from the driver's seat (PRD NFR-3), and needs no
harness pin (all 12 are used, NFR-5). The owner asked for them to be recorded here, one
document each, for review. None is a requirement yet.

They are proposals, not the owner's wishes; those are in [`../Ideas.md`](../Ideas.md). When
one is decided it moves into [`../PRD.md`](../PRD.md), as a requirement or an open question,
and its document here says where it went.

| # | Idea | Changes in the PRD | Hardware |
|---|---|---|---|
| 1 | [Speed without a GPS fix](01-GPS-Speed-Fallback.md): fall back to motor speed until the fix returns | FR-2 (decided), FR-36, FR-35 | None |
| 2 | [Ready to drive, shown by the needles](02-Ready-Shown-By-Needles.md): the needles rise only when the car is live | FR-27 | None |
| 3 | [Warning flash patterns](03-Warning-Flash-Patterns.md): one lamp, a pattern per kind of warning; low charge, power limited, lights left on | FR-34, FR-35, FR-26 | None |
| 4 | [Fault codes on the needles](04-Needle-Fault-Codes.md): read the stored warning with the cluster in the car | NFR-8, FR-34 | None |
| 5 | [Charge needle while charging](05-Charge-Needle-While-Charging.md): the Charge needle shows the pack filling | Goal 2, FR-26 | None |

Each document gives the idea, why, what it touches, what conflicts with a decision already
made, and what is open.
