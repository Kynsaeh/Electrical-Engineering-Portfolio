# 997 EV harness — open questions

Every unanswered question about the harness goes here, grouped by topic.
Add questions as they come up. When one is answered, move it to
**Answered** at the bottom with the date, the answer and where it's
recorded. Details stay in each device's `notes.md`; this file is the index.

**Who answers:** `You` = owner's decision · `Dynam` / `Eaton` / `Maker` =
ask the manufacturer · `Doc` = find a document · `Check` = measure or
inspect on the car.

## Inventory (from the owner's list, 2026-09-30; see `System-Inventory.md`)

| # | Question | Who | Details |
|---|---|---|---|
| INV-1 | Battery box: what plug(s) and pinout on the box side? `01-High-Voltage-Battery-Pack/` has none. **Partial (owner, 2026-09-30): one 30-pin connector out of the box.** Still need the part number and pinout. | You | K1–K6 in the Rev B CSV |
| INV-2b | Vacuum pump quick-disconnect: which connector goes inline on each side of the splice? Does the harness `VP` plug (Yazaki 7282-5575-10) become that disconnect? | You | `Hella-UP28-Vacuum-Pump/notes.md` |
| INV-2c | "Then we're going to connect it to the E module": what exactly connects to the electric parking brake module? The vacuum pump, or something else? | You | owner's note 2026-09-30 |
| INV-3 | Custom vacuum pressure switch: does it go to a VCU input, or switch the pump relay directly? Switch type (NO/NC) and set points? | You | not in the CSV |
| INV-4 | 2-in-1 charger: what's still to add beyond `CHG-SIG`? Other ports (A/B/C images), LVP/LVN rings? | You | `TC-Charger-CD-LWK02/notes.md` |
| INV-5 | "Right fan and left fan: splicing into the A/C tri switch, making our own." Are the radiator fans triggered by the trinary switch's fan contact (J2.16), and is the trinary switch our own part rather than the SW4001C? | You | FAN-3, VCU-4 |
| INV-6 | Power steering pump: which OEM wires, what does it need (KL15 enable, feed, fuse), and which relay/VCU output? | You | not in the CSV |
| INV-7b | Electric parking brake (E-Stopp) module: which of its wires do we splice (J1.25 indicator, J3.24 switch command), plus its power and ground? | You | J1.25, J3.24 |
| INV-8 | Dash cluster on CAN3 conflicts if the BMS/charger/IVT-S/IMD have to move to CAN3 (CAN-1/2). Can the cluster share it? | You / Dynam | J2.33/34 |
| INV-9 | There is a PTC **heater**. How is it wired and controlled: power feed, fuse, relay, and which VCU output? Is it the one behind K5 (the CSV's "PTC thermostat" in series with the K5 coil, J3.14/J1.22), or separate? | You | Rev B CSV |
| INV-12 | Trinary switch and PTC heater: does the trinary switch (or its fan contact) interlock the PTC heater or the fans? Is the trinary our own part rather than the SW4001C? | You | J2.14–16 |
| INV-10 | "Bleed temp": what part is this, and what does it connect to? | You | not identified |
| INV-13 | Accelerator pedal: which six OEM wires are the two 5 V supplies, two signals and two grounds? (Porsche diagram, connector K190, or back-probe with the key on.) | Doc / Check | `Throttle-Pedal/notes.md` |
| INV-14 | Accelerator pedal: where do the two +5 V and the two ground wires join into the VCU's single 5 V (J1.28) and return (J2.28)? | You | same |
| INV-11 | Is anything else on the car not in `System-Inventory.md`? | You | — |

## CAN buses

| # | Question | Who | Details |
|---|---|---|---|
| CAN-1 | In a dual-motor setup (LDU + FDU), must the FDU be wired to CAN2, or can it share CAN1 with the LDU? The plugin manual (p.31) says CAN2 is "automatically reserved for the secondary inverter". | Dynam (added to the drafted email to info@dynamlabs.com 2026-09-30; not sent) | `Main-Harness/notes.md`, open question 2 |
| CAN-2 | Can a built-in BMS type (not Custom Plugin) be read on CAN3? It matters if the BMS, charger, IVT-S and IMD have to move off CAN2. | Dynam (added to the drafted email to info@dynamlabs.com 2026-09-30; not sent) | same |
| CAN-3 | Which bus does the A/C compressor CAN (CTL.5/6) go on, or is it left off? | You | `Benling-AC-Compressor/notes.md` |
| CAN-4 | If the IMD shares a bus with the charger (500 kbit/s), set the IMD to 500 (default 250)? | You | handoff 5 |

## Eaton relay box

| # | Question | Who | Details |
|---|---|---|---|
| EAT-1 | Coil current of the B120-7016J relay (check against the VCU's 1.5 A limit per output; the K10 fans may drive two coils from one output). | Doc | `Eaton-Relay-Box/notes.md` |
| EAT-2 | Where does the fused +12 V for coil common 4E come from, and what fuse? | You | same; ties to PWR-1 |
| EAT-3 | Confirm the proposed relays: pumps 1/2/3 → R1/R5/R9 (10 A), vacuum pump → R3 (20 A). | You | same |
| EAT-4 | Condenser fan (K11): part number and current, so it can be given a relay. | Maker | waiting on the manufacturer |
| EAT-5 | BMS + IMD switched supply (K18): current, so it can be given a relay. | Maker | waiting on the manufacturer |
| EAT-7 | Compressor relay: which 15 A relay (R2 proposed) and which VCU output drives its coil? J3.26 is the last spare low-side output. | You | `Eaton-Relay-Box/notes.md` |
| EAT-8 | Compressor current draw, to confirm the 15 A fuse. | Maker | `Benling-AC-Compressor/notes.md` |
| EAT-6 | Does RapidHarness accept a connector part with no cavities (BLANK-L/BLANK-R)? | Check | same |

## Radiator fans (OEM 997 side radiators)

| # | Question | Who | Details |
|---|---|---|---|
| FAN-1 | Get the factory 997.1 radiator fan wiring diagram (PIWIS / Porsche techinfo): exact wires, relay position and fuse. The forum info is unverified. | Doc | `Eaton-Relay-Box/notes.md`, K10 |
| FAN-2 | Which relay powers the fans: one relay in the right front luggage compartment, or K4/K5 in the central electric unit? The sources conflict. | Doc | same |
| FAN-3 | Fan speed: simple on/off (PWM wire left open = full speed) or variable (VCU drives the yellow/blue PWM wire)? **Deferred by the user 2026-09-30.** | You | same |
| FAN-4 | If variable speed: PWM frequency and duty-cycle range the fans expect. | Doc | same |
| FAN-5 | Where exactly does the harness splice into the OEM fan wiring? | You | same |

## 12 V power and grounds

| # | Question | Who | Details |
|---|---|---|---|
| PWR-1 | **Partly answered 2026-09-30: from the Eaton box** (user). Method: a relay whose coil is never driven; its 87a (NC) is a permanent fused output. J1.34 → R13 87a (`2C`), W42; F13 should be 5 A, not 10 A (check the box takes standard blade fuses). J1.27 KL15 wake can't come from the Eaton box (low-side coils); still open. Original question: Where do the always-on (KL30) feeds come from? Every Eaton fuse feeds a relay. Needed for: VCU logic J1.34 (5 A), VCU HS supply J3.6/7 (15 A), LDU pin 23 and FDU pin 13 (15 A each), IVT-S (3 A), charger SIG.1H. A separate fuse block? | You | handoff 5, conflict 3 |
| PWR-2 | Where is the 12 V battery, and what is the main LV feed / megafuse? | You | not documented |
| PWR-3 | The charger's supplied 25 mm² ground cable is 250 mm with an M6 ring at the car end. Use it on an M6 point, re-terminate it, or make a new cable for the M8 front stud? | You | `TC-Charger-CD-LWK02/notes.md` |
| PWR-4 | Wire sizes for the ground leads: 10 mm² (GXL-8-BLK) suggested, not confirmed. | You | `Main-Harness/notes.md` |
| PWR-5 | Ring and splice part numbers for GND-F/GND-R (about 19 mm² front and 25 mm² rear into each splice). | You | same |
| PWR-6 | A/C compressor LV+ (CTL.1, 9–36 V): feed, fuse and wire size. And its CASE ground. | You | `Benling-AC-Compressor/notes.md` |
| PWR-7 | IVT-S ground (X1.1). | You | `Isabellenhuette-IVT-S/notes.md` |
| PWR-8 | J1.27 KL15 wake taps the 997 ignition switch KL15 wire (decided 2026-09-30, no inline fuse). Which wire and colour at the switch, and what OEM fuse protects it? Must be 10 A or less for 20 AWG, else use 18 AWG. | You / 997 wiring diagram | `Main-Harness/notes.md` |
| PWR-9 | J3.6 / J3.7 VCU_HS_12V (feeds every VCU high-side output: contactor coils, LDU/FDU wake). CSV says fuse box FB-2 KL30, 15 A. **Answered 2026-09-30 (user): every new relay and fuse goes through the Eaton box; OEM 997 circuits that are tapped keep their OEM protection.** Proposed: R14 87a `4G` (F14 15 A, coil 4B never driven) → `SP-VCU-HS12V` → J3.6 + J3.7. Open: user OK on R14 (vs R6); 87a contact rating unverified. | You | `Main-Harness/notes.md` |
| PWR-10 | 12 V bus bar (user, 2026-09-30: "pretty sure we will have a 12V bus bar"). Not in the design yet. Proposed role: DC-DC + 12 V battery → bus bar → Eaton studs 5S–8S and the OEM 997 fuse box feed, each with its own main fuse at the bar. Confirm: location, what feeds it, which loads hang off it, main fuse sizes. | You | `Main-Harness/notes.md` |

## Drive units and pedals

| # | Question | Who | Details |
|---|---|---|---|
| DU-1 | Add the LDU accelerator wires from Dynam's guide (J2.7/J2.8 → LDU 13/14, J2.9 → LDU 15/22)? Rev B marks them spare and proposes J2.9 for the stalk ground. | You | `Tesla-LDU/notes.md` |
| DU-2 | LDU encoder wires (5): add to the harness? | You | same |
| DU-3 | Brake switch: Rev B has none, but Dynam requires one (LDU pins 2/3 or a VCU input; Dynam uses J1.22, which Rev B gives to K5_TAP). Where does it go? | You | `Porsche-Brake-Switch/notes.md` |
| DU-4 | LDU plug contacts take 16 AWG max. Splice the 2.5 mm² LDU.11 and LDU.23 wires down near the plug? | You | handoff 5 |
| DU-5 | Do the coolant pump (6189-1105) and vacuum pump (Yazaki) terminals take the 2.5 / 4 mm² target sizes? | Doc | device notes |
| DU-7 | LDU pin 23 / FDU pin 13 (KL30): the schedule feeds them always-on 12 V from a fuse (15 A). Dynam's guide ties them to the VCU's switched output (J3.5). Which? | You | `Tesla-LDU/notes.md`, `Tesla-FDU/notes.md` |
| DU-8 | The LDU accelerator returns (pins 15/22) need J2.9, which Rev B wants for the stalk ground (O1). Where does the stalk ground go instead? **Answered (user, 2026-09-30): J1.10** (spare analog ground, QSG p.4), splice `SP-STALK-GND`, Black-White 20 AWG. Keeps J2.9 free for DU-1. Depends on VCU-9. | You | Rev B CSV |
| DU-9 | The FDU pinout is from Dynam's example, not Tesla. Verify the pins (and SD-33472-201 cavity numbering) before crimping. | Doc | `Tesla-FDU/notes.md` |
| DU-6 | Replace or delete the stale ICDs in `04-Powertrain-and-Subframes/Docs/` (LDU/FDU Rev A)? | You | handoff 5 |

## Charging (J1772 and charger)

| # | Question | Who | Details |
|---|---|---|---|
| CHG-1 | Pilot ownership: the VCU or the charger (SIG.3A/3B) applies the vehicle-side CP load? Only one should. **Lean (2026-09-30): VCU.** The charger pinout marks SIG.3A CC and 3B CP "reserved", so the charger likely can't own the pilot; the CSV already routes CP/PP to J1.9/J1.8. Awaiting user OK. | You | `Main-Harness/notes.md`, open question 1 |
| CHG-2 | J1772 wiring: splice or inline plug? | You | handoff 4 |
| CHG-3 | Charger SIG.1H always-on feed (not in the CSV). How does the charger's DC-DC wake? | You | `TC-Charger-CD-LWK02/notes.md` |

## VCU pin assignments

| # | Question | Who | Details |
|---|---|---|---|
| VCU-1 | J2.13 is `GEARSEL_LADDER` in the CSV but a temperature input on the VCU. Can it read the stalk ladder? | Dynam (email drafted to info@dynamlabs.com 2026-09-30, with VCU-6; not sent. Repo manuals checked: no pull-up, sensor type or Ain range given) | `Main-Harness/notes.md`, open question 4 |
| VCU-2 | K1/K2 contactor inrush is 3.6 A, over the 1.5 A output rating (O11). How are they driven? | You | Rev B CSV |
| VCU-3 | K4 is driven twice (with K2 and on HS8). Intended? | You | Rev B CSV |
| VCU-4 | A/C trinary switch (J2.14–16): where does its return go (O5)? | You | Rev B CSV |
| VCU-5 | Park button (J1.24) is DIN-H, a switch-to-12 V input. What feeds 12 V to the other side of the button? Not in the CSV (J1.17 `SPARE_12V_OUT` is free). | You / Check | Rev B CSV, Dynam QSG p.4 |
| VCU-6 | Gear ladder: what supplies the ladder's reference voltage? A temperature input may have an internal pull-up. Ain3 (J2.20) would need +5 V (J1.32 `SPARE_5V_A_150MA`) and a pull-up resistor. | Dynam | VCU-1 |
| VCU-7 | The stalk ladder isn't a built-in Dynam shifter type (QSG p.7: digital, CAN keypad, generic CAN, BMW F, Taycan/992, or a custom plugin). Who writes the ladder plugin? **Partly answered from the repo (2026-09-30):** the Plugin Reference Manual lists `getSignal(Ain3)` (volts), `Temp1–4` (°C only) and `requestGear(GEAR_P/R/N/D)` "for custom shifter implementations", so a ladder plugin is supported; we write it. | You | Dynam QSG p.7, Plugin Reference Manual |
| VCU-8 | Cruise control: the repo has none. Rev B uses the OEM cruise stalk only as the gear selector (J2.13 ladder) and park button (J1.24). Keep cruise as a function? If yes, the stalk's set/resume/cancel need inputs the stalk may not have left once it is the gear selector, a VCU plugin, and a cancel on the brake switch (DU-3). **Deferred by the user (2026-09-30); no pins reserved.** | You | Rev B CSV, `System-Inventory.md` |
| VCU-9 | Is the stalk's ladder isolated from the steering column? With the stalk unplugged, check each pin to column metal with a meter (should read open). If a pin is grounded to the body, the J1.10 analog ground (DU-8) can't isolate it and the ladder reading needs another approach. | Check | DU-8 |

## Layout and routing

| # | Question | Who | Details |
|---|---|---|---|
| LAY-1 | Where are the VCU, Eaton box, fuse box and 12 V battery mounted? | You | not documented |
| LAY-2 | Front-to-rear harness route and panel pass-throughs? | You | not documented |
| LAY-3 | HVIL: the loop only covers the charger. Add the pack, LDU and FDU HV connectors? | You | handoff 5 |
| LAY-4 | Vacuum pump wire colour: red (schedule) or DK BLU/YEL (LV guide)? | You | Rev B CSV |

## Housekeeping

| # | Question | Who | Details |
|---|---|---|---|
| HK-1 | BOM row 25: wire with a blank part number. Is TXL-20-BLK not refreshed? | Check | RapidHarness |
| HK-2 | Delete the stray "20 AWG White-Violet" wire part (duplicate of TXL-20-VIO-WHT)? | You | RapidHarness |
| HK-3 | Re-export `Wiring Harness Diagram (Rapid Harness).pdf` (the current one shows 8 wires). | You | `Main-Harness/` |
| HK-4 | An unnamed Library part, `DTM06-12SB`. What to do with each? (The four wrong images in the harness root were deleted 2026-11-26, owner.) | You | handoff 5 |
| HK-5 | Commit the current work (run `/portfolio-audit` first; the repo is private now but will be made public later, so treat it as public)? | You | — |

## Answered

| # | Question | Answer | Date | Recorded in |
|---|---|---|---|---|
| EAT-0 | Do all 16 Eaton relays share one coil common? | Yes: every pin 85 ties to cavity 4E (Eaton internal wiring drawing). | 2026-09-30 | `Eaton-Relay-Box/notes.md` |
| EAT-00 | Coil scheme? | 4E = +12 V, the VCU switches every coil to ground. K10 → J3.22, K11 → J3.23 (Rev B CSV updated). | 2026-09-30 | same, and the Rev B CSV |
| INV-2 | Vacuum pump: splice or plug? | Both. We splice into its wiring and add a connector on each side so it can be quickly disconnected. | 2026-09-30 | `System-Inventory.md` |
| INV-7 | "E-Stopp" module: emergency stop or parking brake? | Electric parking brake (EPB) module, already in the car; we splice into it. | 2026-09-30 | `System-Inventory.md` |
| DU-10 | A/C compressor LV+ (CTL.1): always-on or switched? | Switched through an Eaton relay, 15 A placeholder until the current draw is known. | 2026-09-30 | `Benling-AC-Compressor/notes.md`, `Eaton-Relay-Box/notes.md` |
| INV-15 | Where is the BMS? | Inside the battery box (owner, 2026-09-30). Its harness wires (J1.23 EMG, CAN2 J2.31/32, K18 supply) go to the battery box with K1–K6. | 2026-09-30 | `System-Inventory.md` |
| LAY-0 | Can OEM splices be drawn before the car-side wires are identified? | Yes. The harness is a rough draft: each tap is drawn as a placeholder splice (`SP-…`), and the car-side wires are added later. This replaces the earlier "no placeholder ends" rule for splices. | 2026-09-30 | `Main-Harness/notes.md` |
| FAN-0 | Are the radiators and fans new or OEM? | OEM 997 side radiators and fans (driver and passenger); the harness splices into the OEM wiring. | 2026-09-30 | `Eaton-Relay-Box/notes.md` |
