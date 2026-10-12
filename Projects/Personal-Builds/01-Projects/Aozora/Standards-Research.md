# Aozora Standards Research

Standards, training and liability research for Aozora's PCB and wiring harness work.

> Status: **draft.** Confirm each standard's current revision and applicability before citing it to
> a client. **Core** = needed now for PCBs and harnesses; **Growth** = EV / high-voltage work, the
> likely next step; **Later** = only if the business expands into that area.

---

## 1. Business Reality

Design skill is not the bottleneck. **Niche choice, tooling capital and liability** decide whether
this is a business.

- **OEM supply is closed to a newcomer.** Yazaki, Sumitomo and a few other giants own it on thin
  margins. Entry requires **IATF 16949** certification and **PPAP** approval.
- **Real entry points are low-volume niches:** motorsport, restomod, engine-swap harnesses, EV
  conversions, specialty-vehicle upfitting, prototypes. Each uses different wire, connectors and
  standards.
- **Assembly is commodity labor.** Margin comes from a harness or board designed once and sold
  repeatedly, or from scarce expertise such as high-voltage EV work.

---

## 2. Chosen Niche

**Custom PCBs and wiring harnesses** (for now).

- Low-volume, design-led work: Aozora designs and documents, and sells the engineering, not
  commodity assembly.
- PCBs and harnesses pair naturally: interface boards, breakout / adapter boards and the harnesses
  that connect them.
- Repeatable product path: a harness or board designed once and sold as a kit.
- Proof exists: the Porsche 997 EV harness (VCU+, Eaton relay box and pump, HV/LV wiring).
- **Growth path:** EV / high-voltage integration (scarce expertise, higher margin) once the core
  business is running. See the Growth-tagged standards.

_Open: which end markets to sell harnesses and boards into first (motorsport, restomod, engine
swap, EV conversion, upfitting, prototypes)? That sets which connector families to tool up for._

---

## 3. What to Learn (in order)

1. **Circuit design:** wire sizing by current and voltage drop, derating, fusing (fuses protect the
   wire, not the device), grounding, CAN bus.
2. **Components and crimping:** wire types, connector families, plating, sealing. Crimps are the
   most common failure point. Tooling per terminal family is the hidden capital cost.
3. **Routing:** strain relief, bend radius, abrasion and heat protection.
4. **PCB design:** trace width and spacing for current and voltage, layout for automotive
   environments (vibration, temperature, transients), connector selection at the board edge,
   design for manufacture with the chosen fab / assembly house.
5. **Documentation:** schematic, wire list, formboard drawing, BOM, PCB fab and assembly packages.
6. **Standards:** see Section 4.
7. **Growth:** HV safety (isolation, HVIL, contactors and precharge, safe work practices) before
   taking customer EV work.

**Free and high value:** connector makers' application specs (TE, Amphenol, Deutsch, Molex, Aptiv)
beat most courses.

### Where EE coursework applies

School teaches the physics; the automotive specifics come from standards, supplier data and the
job.

| EE coursework | Harness and EV application |
|---------------|----------------------------|
| Circuits (Ohm's law, power) | Voltage drop and wire sizing |
| Electromagnetics | EMC, shielding, loop area, CISPR 36 |
| Power electronics | Inverter noise, precharge, contactors |
| Heat transfer and materials | Wire ampacity, temperature derating, insulation ratings |
| Signals and communications | CAN bus, termination, noise immunity |

### Circuits study plan (MathAndScience.com, Jason Gibson)

Stop after DC Vols 1-5 and AC Vols 1-3, then start Signals and Systems. Watch the rest alongside
the next subjects, not before them.

**Must watch before moving on**

| Volume | Why |
|--------|-----|
| DC 1-3 (Ohm's law, node / mesh, Thevenin) | The foundation of everything |
| DC 4-5 (capacitors, inductors, RC / RL response) | Signals and Systems starts here; EV precharge is an RC step response |
| AC 1-2 (phasors, AC node / mesh / Thevenin) | Signals and Systems builds on phasors and frequency |
| AC 3 (real and reactive power) | Power electronics, chargers, power factor |

**Watch for power electronics**

| Volume | Why |
|--------|-----|
| AC 7 (mutual inductance, magnetic circuits) | Inductors and coupling; also helps with EMC |
| AC 8 (transformers) | DC-DC converters and on-board chargers |
| AC 4 (three-phase, part 1) | EV motors and inverters are three-phase |

**Optional, when needed**

| Volume | When |
|--------|------|
| DC 6-7 (op-amps) | Sensor interface boards (PCB work) |
| AC 5-6 (three-phase, parts 2-3) | Leans toward grid power; skim for EV work |

If a volume on RLC (second-order) circuits exists, it is must-watch: it bridges to Laplace
transforms, filters and resonance.

**Ready for Signals and Systems when, by hand, you can:**

1. Find a capacitor's voltage over time as it charges through a resistor (RC step response).
2. Solve an AC circuit with phasors and find its Thevenin equivalent.
3. Calculate real, reactive and apparent power for a load.

---

## 4. Standards (by publisher)

Category key: **Harness** = wire, connectors, workmanship; **PCB** = board design and assembly;
**Comms** = vehicle networks; **EMC** = electromagnetic compatibility; **EV** = high-voltage safety;
**Quality** = OEM supply quality systems.

### 4.1 IPC (Association Connecting Electronics Industries)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| IPC/WHMA-A-620 | Acceptability of cable and wire harness assemblies (joint with WHMA) | Harness | Core | To get certified |
| IPC-2221 / IPC-2222 | Generic / rigid PCB design rules | PCB | Core | To review |
| IPC-7351 | Land pattern (footprint) design | PCB | Core | To review |
| IPC-A-600 | Acceptability of bare printed boards | PCB | Core | To review |
| IPC-A-610 | Acceptability of electronic assemblies | PCB | Core | To review |
| IPC J-STD-001 | Soldering requirements | PCB | Core | To review |

### 4.2 SAE International

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| SAE J1128 | Low-voltage primary cable | Harness | Core | Owned: AUG2025 rev (licensed copy, kept out of the public repo) |
| SAE J1654 | High-voltage primary cable | EV | Growth | To review |
| SAE J1673 | High-voltage automotive wiring assembly design | EV | Growth | To review |
| SAE J1772 | Conductive charging coupler | EV | Growth | To review |
| SAE J1939 | Heavy-vehicle CAN protocol | Comms | Later | To review |
| SAE J551-5 | Vehicle-level magnetic and electric field emissions from EVs (US) | EMC | Not pursued | Superseded: SAE's page calls it redundant and outdated next to CISPR 36. Don't buy |

### 4.3 USCAR (US Council for Automotive Research; distributed through SAE)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| USCAR-2 | Automotive connector performance | Harness | Core | To review |
| USCAR-21 | Crimp terminations performance | Harness | Core | To review |

### 4.4 ISO (International Organization for Standardization)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| ISO 11898 | CAN bus | Comms | Core | To review |
| ISO 6722 / ISO 19642 | Road vehicle cables (international) | Harness | Later | To review |
| ISO 16750 (series) | Environmental conditions for vehicle electronics | PCB | Later | To review |
| ISO 7637 (series) | Supply line transients | EMC | Later | To review |
| ISO 11452 (series) | Component immunity | EMC | Later | To review |
| ISO 6469 (series) | Electrically propelled vehicles: safety, isolation, shock protection | EV | Growth | To review |
| ISO 26262 | Functional safety | EV | Later (awareness) | To review |

### 4.5 IEC / CISPR (International Electrotechnical Commission)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| CISPR 25 | Component emissions | EMC | Later | To review |
| CISPR 36:2020 | Whole-vehicle EV emissions, 150 kHz to 30 MHz, protecting off-board receivers (limits at 3 m, sized to protect receivers at 10 m); replaces SAE J551-5 | EMC | Later | To review |

### 4.5a SAC (Standardization Administration of China)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| GB/T 18387-2017 | Vehicle-level magnetic and electric field emissions from EVs (China); stricter than CISPR 36 on magnetic field tests | EMC | Later (only if selling into China) | To review |

### 4.6 AEC (Automotive Electronics Council)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| AEC-Q100 / Q200 | Automotive IC / passive qualification | PCB | Later | To review |

### 4.7 NFPA (National Fire Protection Association)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| NFPA 70E | Electrical safety in the workplace | EV | Growth | To review |

### 4.8 NHTSA (US Department of Transportation)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| FMVSS 305 | Electrolyte spillage and electric shock protection (US) | EV | Growth | To review |

### 4.9 UNECE (UN Economic Commission for Europe)

| Standard | Covers | Category | Priority | Status |
|----------|--------|----------|----------|--------|
| UNECE R100 | Electric powertrain safety (EU / UNECE type approval) | EV | Later | To review |

### 4.10 IATF and AIAG (OEM supply; not a near-term target)

| Standard | Publisher | Covers | Category | Priority |
|----------|-----------|--------|----------|----------|
| IATF 16949 | IATF (International Automotive Task Force) | Automotive quality management | Quality | Not pursued now |
| PPAP | AIAG (Automotive Industry Action Group) | Production part approval | Quality | Not pursued now |

---

## 5. Liability

A fault can burn a car.

- **Test every harness and board:** continuity, pin-out verification, insulation resistance;
  functional test for boards.
- **Keep build records:** serial number, drawing / wire list revision, crimp tool and die used,
  PCB revision and fab lot, test results.
- **Carry product liability insurance.** _Open: get quotes._
- _Open: terms of sale, disclaimers, installer vs end-user responsibility._

---

## 6. Where to Spend

| Item | Why | Est. cost | Status |
|------|-----|-----------|--------|
| IPC/WHMA-A-620 certification | Recognised harness workmanship credential | _TBD_ | |
| IPC-A-610 certification | Recognised board assembly credential | _TBD_ | |
| Correct crimp tools per terminal family | Crimps are the #1 failure point | _TBD_ | |
| Harness test equipment | Continuity / pin-out testing on every build | _TBD_ | |
| Bench hours | Skill only comes from building | Time | |
| Standards documents | See Section 4 | _TBD_ | |

---

## 7. Open Questions

- Which end markets first, and which connector families to tool up for?
- In-house PCB assembly, or design only with a contract fab / assembly house?
- Which standards to buy outright vs read through a library / IHS / SAE Mobilus access?
- Insurance requirements and cost?

## 8. Sources

- _TBD_
