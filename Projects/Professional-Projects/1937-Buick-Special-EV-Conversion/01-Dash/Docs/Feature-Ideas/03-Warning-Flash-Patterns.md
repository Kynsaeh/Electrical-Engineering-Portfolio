# Idea 3: Warning flash patterns

| | |
|---|---|
| Status | **Decided by the owner, 2026-12-04:** the lamp's flash pattern tells the kind of warning, a fast flash for a fault and a slow pulse for take care. Moved into PRD v0.27: FR-34. The three new warnings below (low charge, power limited, lights left on) are not decided: OQ-27 |
| Touches | PRD FR-34, FR-35, FR-26, FR-25 |
| Hardware | None. Firmware only |

## The idea

BRIGHT LIGHTS stays the only warning lamp, but flashes in a different pattern for each kind of
warning, so the driver knows how urgent it is without a second lamp:

| Pattern | Means | Warnings |
|---|---|---|
| Fast flash, about 2 Hz (as now) | Fault: stop soon | FR-35 (1) VCU fault, (2) lost data, (3) gear fault, (4) 12 V not charging |
| Slow pulse, about 0.5 Hz | Take care | Low charge; power limited |
| Short double blink every few seconds, key off | Lights left on | Panel lighting on with the key off |

When two are active, the more urgent pattern wins. High beam stays steady when no warning
is active (FR-25, FR-34).

## Why

Modern cars warn of low fuel or charge, of reduced power, and of lights left on. The owner
dropped POWER LIMITED as a light (FR-34, 2026-11-17), and a second lamp would break the
original look. Patterns add the information without adding a lamp.

## The new warnings

- **Low charge.** Usable charge (message 310, byte 0) below a threshold, for example 10 %,
  set as a calibration value (NFR-7). The Charge needle near E stays the main sign; the pulse
  catches the driver who isn't watching it.
- **Power limited.** The drive unit cuts power when the pack is cold, hot or low, and the car
  suddenly pulls less. The VCU+'s DBC has no derate signal (checked 2026-12-04), so a VCU+
  plugin would send one in a custom message, as message 310 does for the battery.
- **Lights left on.** The board reads the panel-lighting feed (PANEL_N on INTP2) and the
  ignition. Panel lighting on with the key off for more than a set time means the lamps are
  draining the small 12 V battery that keeps the car alive (NFR-1). Today PANEL_N doesn't
  wake the board (circuit design 5.6); it is already on an interrupt pin, so waking on it is a
  firmware change. Awake with the needles parked, the board draws about 35 mA (circuit
  design, section 9), small beside the lamps it is warning about. Stop after a set time, so
  the board doesn't add to the drain indefinitely.

## Conflicts with a decision

- FR-34: warnings apply only with the key on. Lights left on is the one key-off warning.
- FR-34: "The lamp only says that something is wrong." Patterns make it say roughly what.

## Open

- The patterns themselves, tried on the bench lamp behind the real lens. A pattern that reads
  as a fault at a glance matters more than the exact rates.
- The low-charge threshold.
- Whether the owner wants a VCU+ plugin for power limited, and what it sends.
- Lights left on: the delay before it starts, and when it gives up.
