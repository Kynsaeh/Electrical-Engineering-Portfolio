// VCU+ harness pin-out build sheet — Rev B (2026-09-18).
// One row per cavity for J1 / J2 / J3, joining three sources:
//   1. Net names:       ../997EV_VCUplus_ICD_RevA.csv (RapidHarness ICD export, Endpoint,Signal)
//   2. Wires / far end: OneDrive "Electric Supercar/Porsche-997-EV-Wire-Schedule_8.xlsx", Rev AB, tabs
//                       'Wire Schedule' and 'By Component' (VCU+ J1/J2/J3 sections)
//   3. Cavity limits:   TE customer drawing 2-1437285-3 rev P, note 3 (1.25 mm2 only in the outer
//                       columns; every other cavity 0.5-0.85 mm2) and the wire-insulation windows
//                       1.6-1.9 mm (all cavities) / 2.0-2.2 mm (outer columns only).
//   Contacts verified on te.com 2026-09-18: 3-1447221-4 = 0.5 mm2 / 20 AWG, ins. 1.6-1.9, 6 A;
//                       3-1447221-3 = 0.75-1.25 mm2 / 18-16 AWG, ins. 1.6-2.2, 15 A. Both gold interface.
//   4. VCU+ pin functions, ratings, plugs: Dynam Labs VCU+ Quick Start Guide (16 Apr 2026) and Plugin
//                       Reference Manual (12 Sep 2026), both in ../ . QSG p.2: contacts TE 3-1447221-4,
//                       cavity plugs TE 4-1437284-3. QSG p.6: 1.5 A max per HS and per LS output.
//                       QSG p.5: every CAN bus is terminated inside the VCU+. QSG p.4: PWM outputs 250 mA max.
// Colours: the schedule only colours HV (orange), 12 V feeds (red) and grounds (black). Signal colours
//   below are a PROPOSAL for Rev B so the bench can tell wires apart; the wire number is the real ID.
// Run: node make_pinout_sheet.js   -> writes 997EV_VCUplus_Pinout_RevB.csv / .html and the artifact body.
'use strict';
const fs = require('fs');
const path = require('path');
const here = __dirname;

// ---------- ICD net names ----------
const icd = {};
for (const line of fs.readFileSync(path.join(here, '..', '997EV_VCUplus_ICD_RevA.csv'), 'utf8').split(/\r?\n/)) {
  if (!line.trim()) continue;
  const [ep, sig] = line.split(',');
  icd[ep.trim()] = sig.trim();
}

// ---------- Connector geometry (TE 2-1437285-3) ----------
const CONNECTORS = [
  { id: 'J1', pn: '4-1437290-1', ways: 34, key: 2, rows: [9, 8, 8, 9], sheet: 3,
    role: 'Logic supply, digital inputs, pilots, HVIL, pedal reference' },
  { id: 'J2', pn: '4-1437290-0', ways: 34, key: 1, rows: [9, 8, 8, 9], sheet: 3,
    role: 'Analog inputs, CAN 1 / 2 / 3 (terminated inside the VCU+), Ethernet for calibration' },
  { id: 'J3', pn: '3-1437290-7', ways: 26, key: 1, rows: [7, 6, 6, 7], sheet: 4,
    role: 'High-side and low-side outputs (1.5 A max each), output supply and returns' },
];
const BIG = { 34: [1, 9, 10, 17, 18, 25, 26, 34], 26: [1, 7, 8, 13, 14, 19, 20, 26] };
const isBig = (ways, cav) => BIG[ways].includes(cav);

// ---------- Wire classes -> proposed colour, direction, contact ----------
// cls: PWR KL15 GND AGND HS LS DIN AIN REF CANH CANL HVIL PILOT PWM SPARE NC
const CLASS = {
  PWR:   { colour: 'Red',          dir: 'PWR IN',  label: '12 V supply into the VCU' },
  KL15:  { colour: 'Red / White',  dir: 'IN',      label: 'Ignition wake' },
  GND:   { colour: 'Black',        dir: 'GND',     label: 'Power / logic / output return' },
  AGND:  { colour: 'Black / White',dir: 'GND',     label: 'Analog (sensor) ground - NOT chassis' },
  HS:    { colour: 'Violet',       dir: 'OUT (HS)',label: 'High-side output: sources +12 V from VCU_HS_12V' },
  LS:    { colour: 'Grey',         dir: 'OUT (LS)',label: 'Low-side output: sinks to GND_LS' },
  DIN:   { colour: 'Blue',         dir: 'IN',      label: 'Digital input' },
  AIN:   { colour: 'Brown',        dir: 'IN',      label: 'Analog input' },
  REF:   { colour: 'White',        dir: 'OUT',     label: '5 V sensor reference out' },
  CANH:  { colour: 'Yellow',       dir: 'BUS',     label: 'CAN high (twisted with its CAN low)' },
  CANL:  { colour: 'Green',        dir: 'BUS',     label: 'CAN low' },
  HVIL:  { colour: 'Pink',         dir: 'LOOP',    label: 'HV interlock loop' },
  PILOT: { colour: 'Tan',          dir: 'IN',      label: 'J1772 pilot' },
  PWM:   { colour: 'Violet / White', dir: 'OUT',   label: 'Logic-level PWM output (250 mA max)' },
  ETH:   { colour: 'per T568B',    dir: 'BUS',     label: 'Ethernet to a panel-mount RJ-45 (calibration with Bolt)' },
  SPARE: { colour: '',             dir: '',        label: 'Spare - leave empty, fit cavity plug' },
  NC:    { colour: '',             dir: '',        label: 'No connection / do not connect' },
};

// Wire at the pin: default 0.5 mm2 for every signal. Bigger wires are set per row; the check below
// clamps anything the cavity cannot take and records the schedule's original gauge in the note.
const GAUGE = {
  '0.5':  { mm2: '0.5',  awg: '20', contact: '3-1447221-4' },
  '0.75': { mm2: '0.75', awg: '18', contact: '3-1447221-3' },
  '1.0':  { mm2: '1.0',  awg: '18-17', contact: '3-1447221-3' },
  '1.25': { mm2: '1.25', awg: '16', contact: '3-1447221-3' },
};

// ---------- Per-pin wiring (from the Wire Schedule Rev AB) ----------
// [connector, cavity, class, wireNo, far end, fuse, segment, schedule gauge, note]
// Schedule gauge is what Rev AB says; the sheet decides what actually goes into the cavity.
const W = [
  // ----- J1 -----
  ['J1', 1,  'PWM',  'S-51', 'A/C compressor · Sumitomo 6189-1083 pin 3 (PWM)', '—', 'SEG-C', '0.5', '400 Hz, 0 % = 2000 rpm.'],
  ['J1', 8,  'PILOT','S-26', 'J1772 inlet · PP', '—', 'SEG-C', '0.5', 'Proximity pilot. No lock motor; latch is the unplug protection.'],
  ['J1', 9,  'PILOT','S-27', 'J1772 inlet · CP', '—', 'SEG-C', '0.5', 'Control pilot, 1 kHz PWM.'],
  ['J1', 14, 'GND',  'G-10', 'Chassis single point (Z4)', '—', 'Z2', '1.0', 'GND_PWR pair with J1-15.'],
  ['J1', 15, 'GND',  'G-10', 'Chassis single point (Z4)', '—', 'Z2', '1.0', 'GND_PWR pair with J1-14.'],
  ['J1', 22, 'DIN',  'S-44b','K5 DCNHR40PF12 · coil side of the PTC thermostat (tap)', '—', 'SEG-C', '0.5', 'DIN-H 1. Observation only; thermostat is already in series with the K5 coil. Candidate to free for S-24 - see O2.'],
  ['J1', 23, 'DIN',  'S-49', 'Sonal BMS master (leader) · EMG output', '—', 'SEG-A', '0.5', 'DIN-H 2. Leader only. Fail-safe: energised = healthy, drops on fault or loss of power.'],
  ['J1', 24, 'DIN',  'S-54', 'Park button contact (OEM cruise stalk)', '—', 'Z2', '0.5', 'DIN-H 3. Own wire, deliberately off the gear ladder.'],
  ['J1', 25, 'DIN',  'S-31', 'E-Stopp module · Indicator', '—', 'Z2', '0.5', 'DIN-H 4. Parking-brake engaged feedback.'],
  ['J1', 27, 'KL15', 'S-01', 'Ignition switch KL15 via fuse box FB-3', '5 A', 'Z2', '0.5', 'Wake-up.'],
  ['J1', 28, 'REF',  'S-42', 'Accelerator pedal · Supply', '—', 'Z2', '0.5', '+5 V A feeds BOTH pedal tracks (Dynam QSG p.11 reference wiring). 5V_B not needed - O4 closed.'],
  ['J1', 30, 'HVIL', 'S-60', 'CD-LWK02 charger · Molex 4C', '—', 'SEG-B', '0.5', 'HVIL out.'],
  ['J1', 31, 'HVIL', 'S-61', 'CD-LWK02 charger · Molex 4D', '—', 'SEG-B', '0.5', 'HVIL return.'],
  ['J1', 33, 'GND',  'G-10', 'Chassis single point (Z4)', '—', 'Z2', '1.0', 'GND_LOGIC.'],
  ['J1', 34, 'PWR',  'L-10', 'Fuse box FB-1 (KL30)', '5 A', 'Z2', '1.0', 'Permanent, so an EVSE plug-in can wake the car.'],
  // ----- J2 -----
  ['J2', 1,  'ETH',  'E-01', 'Panel-mount RJ-45 · pin 1 (white/orange)', '—', 'Z2', '0.5', 'Ethernet RX-. Not in schedule Rev AB - proposed wire number, see O12.'],
  ['J2', 2,  'ETH',  'E-02', 'Panel-mount RJ-45 · pin 2 (orange)', '—', 'Z2', '0.5', 'Ethernet RX+. See O12.'],
  ['J2', 3,  'ETH',  'E-03', 'Panel-mount RJ-45 · pin 3 (white/green)', '—', 'Z2', '0.5', 'Ethernet TX-. See O12.'],
  ['J2', 4,  'ETH',  'E-04', 'Panel-mount RJ-45 · pin 6 (green)', '—', 'Z2', '0.5', 'Ethernet TX+. See O12.'],
  ['J2', 13, 'AIN',  'S-52', 'OEM cruise stalk · ladder signal', '—', 'Z2', '0.5', 'R / N / D as three resistances (Q43, SH-21). Dynam QSG p.5 lists J2-13 as Analog Temperature 4, a thermistor input read in degrees C - see O10; J2-20..23 (Ain3-6) are the spare voltage inputs.'],
  ['J2', 14, 'DIN',  'S-46', 'SW4001C trinary switch · LPCO', '—', 'SEG-C', '0.5', 'DIN-L 5. Thresholds open - Q19. Switch return not yet assigned - see O5.'],
  ['J2', 15, 'DIN',  'S-46', 'SW4001C trinary switch · HPCO', '—', 'SEG-C', '0.5', 'DIN-L 6. See O5.'],
  ['J2', 16, 'DIN',  'S-47', 'SW4001C trinary switch · fan contact', '—', 'SEG-C', '0.5', 'DIN-L 7. Doubles as compressor health check. See O5.'],
  ['J2', 17, 'DIN',  'S-45', 'OEM HVAC harness · blower on', '—', 'Z2', '0.5', 'DIN-L 8. Interlocks K5 - never heat without airflow.'],
  ['J2', 18, 'AIN',  'S-40', 'Accelerator pedal · Track 1', '—', 'Z2', '0.5', ''],
  ['J2', 19, 'AIN',  'S-41', 'Accelerator pedal · Track 2', '—', 'Z2', '0.5', ''],
  ['J2', 28, 'AGND', 'S-43', 'Accelerator pedal · Return', '—', 'Z2', '0.5', 'Schedule also lands S-53 (stalk sensor ground) here - one cavity cannot take two crimps. See O1.'],
  ['J2', 29, 'CANH', 'C-01a','Tesla LDU · AMPSEAL pin 4 (CAN H)', '—', 'SEG-B', '0.5 TP', 'CAN1. Twisted with J2-30. Bus continues LDU 19/20 -> FDU 2/1 (reversed), 120 R at the FDU plug. The VCU+ end of every bus is terminated internally (QSG p.5) - one 120 R at the far end only.'],
  ['J2', 30, 'CANL', 'C-01a','Tesla LDU · AMPSEAL pin 5 (CAN L)', '—', 'SEG-B', '0.5 TP', 'CAN1.'],
  ['J2', 31, 'CANH', 'C-02', 'Sonal BMS master (leader) · CAN H', '—', 'SEG-A', '0.5 TP', 'CAN2. Also carries charger (C-04), IVT-S (C-06), IMD (C-07). BMS pins pending Q32.'],
  ['J2', 32, 'CANL', 'C-02', 'Sonal BMS master (leader) · CAN L', '—', 'SEG-A', '0.5 TP', 'CAN2.'],
  ['J2', 33, 'CANH', 'C-05', 'Instrument cluster · CAN H', '—', 'Z2', '0.5 TP', 'CAN3. 120 R at the binnacle.'],
  ['J2', 34, 'CANL', 'C-05', 'Instrument cluster · CAN L', '—', 'Z2', '0.5 TP', 'CAN3.'],
  // ----- J3 -----
  ['J3', 1,  'GND',  'G-11', 'Chassis single point (Z4)', '—', 'Z2', '2.5 x3', 'GND_LS, one of three.'],
  ['J3', 2,  'HS',   'S-10', 'K3 pre-charge relay · coil +', 'via L-11', 'SEG-A', '0.5', 'HS 1.'],
  ['J3', 3,  'HS',   'S-11', 'K1 GV200MA-1 · X1 (red)', 'via L-11', 'SEG-A', '0.5', 'HS 2. 0.13 A hold, 3.6 A for 75 ms - above the 1.5 A per-output rating, see O11.'],
  ['J3', 4,  'HS',   'S-12', 'K2 GV200MA-1 · X1 (red)', 'via L-11', 'SEG-A', '0.5', 'HS 3. K4 is commanded with this one. Same 3.6 A inrush - see O11.'],
  ['J3', 5,  'HS',   'L-13', 'Tesla LDU · AMPSEAL pin 1 (KL15_PWR)', 'via L-11', 'SEG-B', '1.0', 'HS 4. Switched 12 V - the VCU wakes the LDU.'],
  ['J3', 6,  'PWR',  'L-11', 'Fuse box FB-2 (KL30)', '15 A', 'Z2', '2.5 x2', 'VCU_HS_12V, one of two. Feeds every HS output.'],
  ['J3', 7,  'PWR',  'L-11', 'Fuse box FB-2 (KL30)', '15 A', 'Z2', '2.5 x2', 'VCU_HS_12V, two of two.'],
  ['J3', 8,  'GND',  'G-11', 'Chassis single point (Z4)', '—', 'Z2', '2.5 x3', 'GND_LS, two of three.'],
  ['J3', 9,  'GND',  'G-11', 'Chassis single point (Z4)', '—', 'Z2', '2.5 x3', 'GND_LS, three of three.'],
  ['J3', 11, 'HS',   'L-15', 'Tesla FDU · MX150 pin 10 (KL15_PWR)', 'via L-11', 'SEG-C', '1.0', 'HS 5. Switched 12 V - the VCU wakes the FDU.'],
  ['J3', 12, 'HS',   'S-16', 'Fuse box relay K10 · coil', '—', 'Z2', '0.5', 'HS 6. Radiator fan. Coil returns to ground in the box.'],
  ['J3', 13, 'HS',   'S-17', 'Fuse box relay K11 · coil', '—', 'Z2', '0.5', 'HS 7. Condenser fan.'],
  ['J3', 14, 'LS',   'S-14', 'K5 DCNHR40PF12 · A2 (-) via PTC thermostat', '—', 'SEG-A', '0.5', 'LS 1. Thermostat in series with the coil.'],
  ['J3', 15, 'LS',   'S-15', 'K6 DCNHR40PF12 · A2 (-)', '—', 'SEG-A', '0.5', 'LS 2.'],
  ['J3', 16, 'LS',   'S-50', 'A/C compressor · Sumitomo 6189-1083 pin 2 (STB)', '—', 'SEG-C', '0.5', 'LS 3. LOW = run.'],
  ['J3', 17, 'LS',   'S-18', 'Fuse box relay K12 · coil', '—', 'Z2', '0.5', 'LS 4. Vacuum pump. Coil fed +12 V in the box, VCU sinks it.'],
  ['J3', 18, 'LS',   'S-19', 'Fuse box relay K13 · coil', '—', 'Z2', '0.5', 'LS 5. Coolant pump 1 (LDU loop).'],
  ['J3', 19, 'HS',   'S-13', 'K4 DCNHR40PF12 · A1 (+)', 'via L-11', 'SEG-A', '0.5', 'HS 8. Closes with K2, not K1 - SH-12.'],
  ['J3', 20, 'LS',   'S-20', 'Fuse box relay K14 · coil', '—', 'Z2', '0.5', 'LS 6. Coolant pump 2 (FDU loop).'],
  ['J3', 21, 'LS',   'S-21', 'Fuse box relay K15 · coil', '—', 'Z2', '0.5', 'LS 7. Coolant pump 3 (battery loop).'],
  ['J3', 24, 'LS',   'S-30', 'E-Stopp module · switch input', '—', 'Z2', '0.5', 'LS 10. Parallels the billet button.'],
  ['J3', 25, 'LS',   'S-28', 'Fuse box relay K18 · coil', '—', 'Z2', '0.5', 'LS 11. BMS + IMD switched supply.'],
];

// Wire actually crimped, where it differs from the schedule (cavity limits, drawing note 3).
// Everything not listed here uses the schedule gauge unchanged.
const AT_PIN = {
  'J1.14': '0.75', 'J1.15': '0.75', 'J1.33': '0.75',      // inner cavities: 0.85 mm2 max, schedule 1.0
  'J1.34': '1.0',                                           // outer, 1.0 fits (ins. OD <= 2.2 mm)
  'J3.5': '0.75', 'J3.11': '0.75',                          // inner cavities, schedule 1.0
  'J3.6': '0.75', 'J3.7': '1.25',                           // schedule 2.5 x2: 6 inner, 7 outer
  'J3.1': '1.25', 'J3.8': '1.25', 'J3.9': '0.75',           // schedule 2.5 x3: 1 & 8 outer, 9 inner
};

// ---------- Build rows ----------
const rows = [];
const byEp = {};
for (const w of W) byEp[`${w[0]}.${w[1]}`] = w;
for (const c of CONNECTORS) {
  for (let cav = 1; cav <= c.ways; cav++) {
    const ep = `${c.id}.${cav}`;
    const net = icd[ep] || '';
    const w = byEp[ep];
    const big = isBig(c.ways, cav);
    let cls, wire = '', far = '', fuse = '', seg = '', sched = '', note = '';
    if (w) { [, , cls, wire, far, fuse, seg, sched, note] = w; }
    else if (net === 'NC' || net.startsWith('DNC_')) { cls = 'NC'; note = net === 'NC' ? 'No connection - leave empty.' : 'DO NOT CONNECT (per ICD). Leave empty.'; }
    else if (ep === 'J1.26') { cls = 'SPARE'; note = 'DINH5 (switch-to-12 V input). Home for S-24 IMD fault latch if GFM OUT1 sources 12 V - O2.'; }
    else if (ep === 'J1.18') { cls = 'SPARE'; note = 'DINL1 (switch-to-ground input). Home for S-24 IMD fault latch if GFM OUT1 pulls to ground - O2.'; }
    else if (ep === 'J2.9') { cls = 'SPARE'; note = 'Analog ground spare - recommended home for S-53 stalk sensor ground (O1).'; }
    else if (ep === 'J2.20') { cls = 'SPARE'; note = 'Ain3, voltage input - candidate for the gear ladder S-52 if J2-13 does not suit (O10).'; }
    else if (ep === 'J1.29') { cls = 'SPARE'; note = '+5VDC B. Not needed: Dynam feeds both pedal tracks from 5V A (O4 closed).'; }
    else { cls = 'SPARE'; }
    let g = null;
    if (w) {
      const key = AT_PIN[ep] || sched.replace(' TP', '');
      g = GAUGE[key];
      if (AT_PIN[ep]) {
        note = `Schedule Rev AB says ${sched} mm2 - ${big ? 'this cavity takes 1.25 mm2 max' : 'inner cavity, 0.85 mm2 max'} (TE note 3). Crimp ${g.mm2} mm2 here; splice to the schedule gauge within ~150 mm of the plug. See O3. ` + note;
      }
    }
    rows.push({
      conn: c.id, cav, net, cls, big,
      dir: CLASS[cls].dir, wire, far, fuse, seg,
      mm2: g ? g.mm2 : '', awg: g ? g.awg : '', tp: /TP/.test(sched) ? 'twisted pair' : '',
      colour: w ? (cls === 'ETH' ? far.replace(/.*\((.*)\).*/, '$1') : CLASS[cls].colour) : '',
      contact: g ? g.contact : (cls === 'NC' || cls === 'SPARE' ? 'cavity plug' : ''),
      sched, note: note.trim(),
    });
  }
}

// ---------- Open items ----------
const OPEN = [
  ['O1', 'J2-28 is double-booked', 'The schedule lands both S-43 (pedal return) and S-53 (cruise-stalk sensor ground) on J2-28. One cavity, one crimp. Recommended: move S-53 to J2-9 (SPARE_AGND); J1-10 / J1-11 are also AGND spares. Alternative: splice the two returns ~150 mm before the plug.'],
  ['O2', 'IMD fault latch S-24 has no pin - seven inputs are free', 'The schedule assumes only eight digital inputs and proposes freeing J1-22 (K5 tap). The Dynam Quick Start Guide (p.4-5) and Plugin Manual list fifteen: DIN-L 1-10 and DIN-H 1-5. Free: J1-18..21 (DIN-L 1-4), J1-26 (DIN-H 5), J2-26/27 (DIN-L 9/10). The QSG example diagrams switch DIN-L inputs to ground and DIN-H inputs to +12 V. GFM v2 OUT1 is named -IsoFaultLatch (active-low): if it pulls to ground use J1-18 (DIN-L 1); if it sources 12 V use J1-26 (DIN-H 5). Keep the K5 tap on J1-22 either way.'],
  ['O10', 'Gear ladder on a thermistor input', 'ICD Rev A names J2-13 GEARSEL_LADDER and the schedule lands S-52 there as "analog in". Dynam QSG p.5 lists J2-13 as Analog Temperature 4 - a thermistor input the plugin reads as Temp4 in degrees C, not volts. A resistance ladder can be read through a temperature input, but the plugin sees a temperature, not a voltage. If the plugin logic wants volts, move S-52 to J2-20 (Ain3) and rename the net. Decide with the plugin author before crimping.'],
  ['O11', 'Contactor coil inrush vs 1.5 A output rating', 'Dynam QSG p.6: maximum 1.5 A per high-side and per low-side output. K1 and K2 (GV200MA-1) draw 3.6 A for 75 ms on pull-in, 0.13 A hold. Dynam\'s own LDU example drives the contactors straight from HS outputs and requires economised contactors, so the peak is probably tolerated, but confirm with Dynam support (support@dynamlabs.com) or fit pilot relays. Also check K3, K4, K5, K6 coil currents against 1.5 A - K3 is unmeasured per the schedule.'],
  ['O12', 'Ethernet is required for calibration', 'Dynam QSG p.8-9: an Ethernet link to Bolt is needed for calibration and firmware; wire it to a panel-mount RJ-45 and do not splice individual conductors. The schedule has no Ethernet wires. Rows E-01..E-04 on J2-1..4 are proposed (RJ-45 pins 1/2/3/6 per QSG p.11). CAT5e conductors are 24 AWG, below the 0.5 mm2 contact range - use a stranded patch lead and check the crimp, or a short 0.5 mm2 pigtail to a sealed RJ-45 bulkhead. Add to the schedule.'],
  ['O9', 'CAN2 may be claimed by the second drive unit', 'The Dynam manual: CAN1 is "typically reserved for the inverter"; CAN2 is "automatically reserved for the secondary inverter when one is configured"; CAN3 is the general-purpose bus. The schedule daisy-chains LDU and FDU on CAN1 and puts BMS, charger, IVT-S and IMD on CAN2. If the FDU is configured as the secondary inverter the VCU will expect it on CAN2 and the BMS traffic collides. Confirm with Dynam how a dual-inverter car should use the buses before the J2-29..34 pairs are cut to length; the cavities do not change, the far ends might.'],
  ['O3', 'Schedule gauges that do not fit Superseal 1.0', 'TE drawing note 3: 0.5-0.85 mm2 in every cavity, 1.25 mm2 only in the outer columns (J1/J2: 1, 9, 10, 17, 18, 25, 26, 34; J3: 1, 7, 8, 13, 14, 19, 20, 26). Affected: G-10 (1 mm2 on J1-14/15/33), G-11 (2.5 mm2 x3 on J3-1/8/9), L-11 (2.5 mm2 x2 on J3-6/7), L-13 and L-15 (1 mm2 on J3-5/11). The sheet gives the wire that fits each cavity; run the schedule gauge to a splice near the plug. FB-2 (15 A) then protects a 0.75 mm2 lead into J3-6 - accept as a short-lead exception or drop FB-2 to 10 A if the high-side load budget allows.'],
  ['O4', 'Pedal 5V_B and second return - CLOSED', 'Dynam QSG p.11 reference wiring feeds both pedal +5 V pins from +5VDC A (J1-28) and returns both signal grounds to J2-28. No 5V_B wire needed. Rev A draft note withdrawn.'],
  ['O5', 'Trinary switch returns', 'S-46 and S-47 are single wires into DIN-L 5/6/7. The SW4001C is two isolated contact pairs; each pair needs a return. Dynam QSG diagrams show DIN-L inputs switched to ground (R/N/D switches on DIN-L 1-3), so the returns are chassis ground. Add the return wires to the schedule.'],
  ['O6', 'Cavity plugs - CLOSED', 'Dynam QSG p.2: cavity plugs for unused pins are TE 4-1437284-3; contacts TE 3-1447221-4. J1 has 19 empty cavities, J2 has 12, J3 has 4 = 35 plugs. (QSG prints the contact as "AWG 20, 1.5 mm2"; te.com says 0.5 mm2 - the AWG is the reliable figure.)'],
  ['O7', 'Which face is numbered', 'The TE drawing does not say which physical face its cavity numbers are on. Confirm against the numbers moulded into the housing before inserting the first contact. The mirrored maps in VCUplus_cavity_maps.pdf cover the other case.'],
  ['O8', 'Far-end items still open in the schedule', 'BMS CAN2 pins (Q32), cruise-stalk ladder values and pinout (Q43 / SH-21), trinary thresholds (Q19), brake-switch routing via the LDU (Q22). None change the VCU+ side.'],
];

// ---------- CSV ----------
const q = s => /[",\n]/.test(s) ? `"${String(s).replace(/"/g, '""')}"` : s;
const head = ['Connector', 'Cavity', 'Net (ICD RevA)', 'Class', 'Direction (VCU view)', 'Wire No', 'Far end - component · pin',
  'Wire at pin (mm2)', 'AWG', 'Twist', 'Colour (proposed)', 'Contact PN', 'Outer column (1.25 mm2 OK)', 'Fuse', 'Segment', 'Schedule gauge (Rev AB)', 'Notes'];
const csv = [head.join(',')].concat(rows.map(r => [r.conn, r.cav, r.net, r.cls, r.dir, r.wire, r.far, r.mm2, r.awg, r.tp, r.colour,
  r.contact, r.big ? 'yes' : '', r.fuse, r.seg, r.sched, r.note].map(q).join(','))).join('\n');
fs.writeFileSync(path.join(here, '997EV_VCUplus_Pinout_RevB.csv'), csv + '\n');

// ---------- Cavity map SVG (layout from make_cavity_maps.js) ----------
const FILL = {
  PWR: '#d7332b', KL15: '#d7332b', GND: '#2b2b2b', AGND: '#6b6b6b', HS: '#7a3fb5', LS: '#8d949c',
  DIN: '#2a63c9', AIN: '#8a5a2b', REF: '#e9e9e9', CANH: '#e8c21c', CANL: '#2f9e44', HVIL: '#e26aa5',
  PILOT: '#c9a66b', PWM: '#a37bd1', ETH: '#3aa6a0', SPARE: 'none', NC: 'url(#hatch)',
};
const DARK_TEXT = new Set(['REF', 'CANH', 'SPARE', 'NC', 'PILOT']);
function esc(s) { return String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;'); }
function svgMap(c) {
  const PX = 88, PY = 82, R = 17;
  const cols = Math.max(...c.rows);
  const W = 40 + (cols - 1) * PX + 2 * R + 40;
  const H = 46 + (c.rows.length - 1) * PY + 2 * R + 34;
  const o = [];
  o.push(`<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 ${W} ${H}" class="cavmap" role="img" aria-label="${c.id} cavity map, view as numbered on TE drawing 2-1437285-3, latch at top">`);
  o.push(`<defs><pattern id="hatch" width="6" height="6" patternUnits="userSpaceOnUse" patternTransform="rotate(45)"><line x1="0" y1="0" x2="0" y2="6" stroke="#999" stroke-width="2"/></pattern></defs>`);
  o.push(`<rect x="8" y="30" width="${W - 16}" height="${H - 38}" rx="14" fill="none" stroke="currentColor" stroke-width="1.6"/>`);
  o.push(`<rect x="${W / 2 - 30}" y="18" width="60" height="12" fill="none" stroke="currentColor" stroke-width="1.6"/>`);
  o.push(`<text x="${W / 2}" y="13" text-anchor="middle" font-size="9" fill="currentColor" letter-spacing="1">LATCH</text>`);
  let n = 1;
  c.rows.forEach((count, ri) => {
    const off = (cols - count) / 2;
    for (let i = 0; i < count; i++) {
      const cav = n++;
      const r = rows.find(x => x.conn === c.id && x.cav === cav);
      const cx = 40 + R + (off + i) * PX;
      const cy = 46 + ri * PY + R;
      const used = r.wire !== '';
      const fill = used ? FILL[r.cls] : (r.cls === 'NC' ? FILL.NC : 'none');
      const txt = used && !DARK_TEXT.has(r.cls) ? '#fff' : 'currentColor';
      o.push(`<circle cx="${cx}" cy="${cy}" r="${R}" fill="${fill}" stroke="currentColor" stroke-width="${r.big ? 3.2 : 1.2}"/>`);
      o.push(`<text x="${cx}" y="${cy + 4.5}" text-anchor="middle" font-size="13" font-weight="700" fill="${txt}">${cav}</text>`);
      const lab = used ? r.wire : (r.cls === 'NC' ? (r.net === 'NC' ? 'NC' : 'DNC') : '');
      if (lab) o.push(`<text x="${cx}" y="${cy + R + 12}" text-anchor="middle" font-size="9.5" font-family="var(--mono)" fill="currentColor">${esc(lab)}</text>`);
    }
  });
  o.push('</svg>');
  return o.join('');
}

// ---------- HTML ----------
const css = `
:root{--bg:#f3f5f7;--panel:#ffffff;--ink:#141a21;--muted:#5b6672;--line:#d3d9df;--accent:#1f4e9c;--accent-ink:#ffffff;--flag:#b3261e;--flag-bg:#fbeae8;--band:#e8edf2;--mono:"IBM Plex Mono",Consolas,monospace;--sans:"IBM Plex Sans",system-ui,Segoe UI,sans-serif}
@media (prefers-color-scheme:dark){:root:not([data-theme="light"]){--bg:#0f1418;--panel:#171d23;--ink:#e6ebef;--muted:#9aa6b1;--line:#2b343d;--accent:#7fb0ff;--accent-ink:#0f1418;--flag:#ff8a80;--flag-bg:#3a1f1d;--band:#1f272f}}
:root[data-theme="dark"]{--bg:#0f1418;--panel:#171d23;--ink:#e6ebef;--muted:#9aa6b1;--line:#2b343d;--accent:#7fb0ff;--accent-ink:#0f1418;--flag:#ff8a80;--flag-bg:#3a1f1d;--band:#1f272f}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink);font-family:var(--sans);font-size:14px;line-height:1.45}
.wrap{max-width:1180px;margin:0 auto;padding:24px 16px 48px}
h1{font-size:26px;margin:0 0 4px;letter-spacing:-.01em;text-wrap:balance}
h2{font-size:20px;margin:0;letter-spacing:-.01em}
h3{font-size:15px;margin:22px 0 8px;text-transform:uppercase;letter-spacing:.08em;color:var(--muted)}
.sub{color:var(--muted);margin:0 0 18px}
.meta{display:flex;flex-wrap:wrap;gap:8px 20px;font-size:13px;color:var(--muted);margin-bottom:22px}
.meta b{color:var(--ink);font-weight:600}
.conn{background:var(--panel);border:1px solid var(--line);border-radius:10px;padding:18px 16px;margin:18px 0;break-inside:avoid-page}
.conn header{display:flex;flex-wrap:wrap;align-items:baseline;gap:6px 16px;margin-bottom:4px}
.conn header .pn{font-family:var(--mono);color:var(--muted)}
.conn .role{color:var(--muted);margin:0 0 10px}
.cavmap{width:100%;max-width:900px;height:auto;display:block;margin:6px auto 4px;color:var(--ink)}
.mapnote{font-size:12px;color:var(--muted);text-align:center;margin:0 0 12px}
.tblwrap{overflow-x:auto;-webkit-overflow-scrolling:touch}
table{border-collapse:collapse;width:100%;font-size:12.5px}
th,td{border-bottom:1px solid var(--line);padding:5px 7px;text-align:left;vertical-align:top}
th{background:var(--band);font-weight:600;white-space:nowrap;position:sticky;top:0}
td.n{font-family:var(--mono);font-variant-numeric:tabular-nums;font-weight:700;white-space:nowrap}
td.m{font-family:var(--mono);white-space:nowrap}
tr.empty td{color:var(--muted)}
tr.nc td{color:var(--muted);font-style:italic}
td.note{min-width:220px}
.big::after{content:"\\25CF";color:var(--accent);margin-left:4px;font-size:9px;vertical-align:middle}
.flag{color:var(--flag);font-weight:600}
.legend{display:flex;flex-wrap:wrap;gap:6px 14px;font-size:12px;margin:8px 0 0}
.legend span{display:inline-flex;align-items:center;gap:6px}
.legend i{width:14px;height:14px;border-radius:50%;border:1px solid var(--ink);display:inline-block}
.open{background:var(--panel);border:1px solid var(--line);border-radius:10px;padding:6px 16px 10px;break-inside:avoid-page}
.open ol{padding-left:0;list-style:none;margin:0}
.open li{display:grid;grid-template-columns:44px 1fr;gap:8px;padding:9px 0;border-bottom:1px solid var(--line)}
.open li:last-child{border-bottom:0}
.open .id{font-family:var(--mono);font-weight:700;color:var(--flag)}
.open b{display:block;margin-bottom:2px}
.parts td.m{white-space:normal}
.small{font-size:12px;color:var(--muted)}
@media print{
  @page{size:A4 landscape;margin:10mm}
  body{background:#fff;color:#000;font-size:11px}
  .wrap{max-width:none;padding:0}
  .conn,.open{border:0;padding:0;page-break-after:always;break-after:page}
  .cavmap{max-width:720px}
  th{position:static}
  table{font-size:10px}
}
`;

const fontLink = `<link rel="stylesheet" href="https://fonts.googleapis.com/css2?family=IBM+Plex+Sans:wght@400;600;700&family=IBM+Plex+Mono:wght@400;700&display=swap">`;

function table(c) {
  const rs = rows.filter(r => r.conn === c.id);
  const tr = rs.map(r => {
    const cls = r.wire ? '' : (r.cls === 'NC' ? 'nc' : 'empty');
    const flagged = /Schedule Rev AB says|See O1\b|see O1[012]\b|O10|O11|O12/.test(r.note);
    return `<tr class="${cls}">
<td class="n${r.big ? ' big' : ''}">${r.cav}</td>
<td class="m">${esc(r.net)}</td>
<td class="m">${esc(r.wire)}</td>
<td>${esc(r.dir)}</td>
<td>${esc(r.far)}</td>
<td class="m">${r.mm2 ? `${r.mm2} mm² · ${r.awg} AWG${r.tp ? ' · TP' : ''}` : (r.cls === 'NC' ? '' : '—')}</td>
<td>${esc(r.colour)}</td>
<td class="m">${esc(r.contact)}</td>
<td class="m">${esc(r.fuse)}</td>
<td class="note">${flagged ? '<span class="flag">⚑ </span>' : ''}${esc(r.note)}</td>
</tr>`;
  }).join('\n');
  return `<div class="tblwrap"><table>
<thead><tr><th>Cav</th><th>Net (ICD)</th><th>Wire</th><th>Dir</th><th>Far end — component · pin</th><th>Wire at pin</th><th>Colour*</th><th>Contact</th><th>Fuse</th><th>Notes</th></tr></thead>
<tbody>${tr}</tbody></table></div>`;
}

const legend = `<div class="legend">` + Object.entries(CLASS).filter(([k]) => !['SPARE', 'NC'].includes(k)).map(([k, v]) =>
  `<span><i style="background:${FILL[k]}"></i>${esc(k)} — ${esc(v.colour)}</span>`).join('') +
  `<span><i style="background:none;border-width:3px"></i>thick ring = outer column, accepts 1.25 mm²</span><span><i style="background:url(#hatch);background:repeating-linear-gradient(45deg,#999 0 1px,transparent 1px 4px)"></i>NC / DNC</span></div>`;

const used = c => rows.filter(r => r.conn === c.id && r.wire).length;
const body = `<title>VCU+ Harness Pin-out</title>
${fontLink}
<style>${css}</style>
<div class="wrap">
<h1>VCU+ Harness Pin-out — Rev B</h1>
<p class="sub">Porsche 997 EV · TE Superseal 1.0 plugs J1 / J2 / J3 · one row per cavity, what goes in it and where the other end lands.</p>
<div class="meta">
<span><b>Net names</b> ICD Rev A (RapidHarness export, 2026-09-17)</span>
<span><b>Wires, fuses, far ends</b> Wire Schedule Rev AB (2026-09-18)</span>
<span><b>Cavity layout &amp; wire limits</b> TE dwg 2-1437285-3 rev P</span>
<span><b>Pin functions, ratings, plugs</b> Dynam VCU+ Quick Start Guide (2026-04-16), Plugin Manual (2026-09-12)</span>
<span><b>Contacts</b> te.com, 2026-09-18</span>
<span><b>Sheet</b> 2026-09-18</span>
</div>
<p class="small">Maps are drawn as numbered on the TE drawing, latch at top, looking at the wire-entry face is <em>not</em> stated by TE — confirm the moulded numbers before inserting the first contact (O7). Cavity labels on the maps are wire numbers; print those on the wire at both ends. *Colours for signal wires are a Rev B proposal (the schedule leaves them blank); power red, ground black and HV orange are from the schedule.</p>
${legend}
${CONNECTORS.map(c => `<section class="conn">
<header><h2>${c.id}</h2><span class="pn">TE ${c.pn} · Superseal 1.0 · ${c.ways}-way · 4-row · key ${c.key} · socket contacts</span><span class="small">${used(c)} of ${c.ways} cavities wired</span></header>
<p class="role">${esc(c.role)}</p>
${svgMap(c)}
<p class="mapnote">Cavity numbers per TE drawing sheet ${c.sheet}. Thick ring = outer column (1.25 mm² / insulation 2.0–2.2 mm OK); all others 0.5–0.85 mm², insulation 1.6–1.9 mm.</p>
${table(c)}
</section>`).join('\n')}

<h3>Open items — decide before crimping</h3>
<section class="open"><ol>
${OPEN.map(([id, t, d]) => `<li><span class="id">${id}</span><div><b>${esc(t)}</b>${esc(d)}</div></li>`).join('\n')}
</ol></section>

<h3>Parts at the VCU end</h3>
<section class="conn parts"><div class="tblwrap"><table>
<thead><tr><th>Item</th><th>Part</th><th>Use</th><th>Qty (wired cavities)</th></tr></thead>
<tbody>
<tr><td>Housing J1</td><td class="m">TE 4-1437290-1</td><td>34-way, key 2</td><td>1</td></tr>
<tr><td>Housing J2</td><td class="m">TE 4-1437290-0</td><td>34-way, key 1</td><td>1</td></tr>
<tr><td>Housing J3</td><td class="m">TE 3-1437290-7</td><td>26-way, key 1</td><td>1</td></tr>
<tr><td>Socket contact, 0.5 mm² (20 AWG)</td><td class="m">TE 3-1447221-4</td><td>Insulation 1.6–1.9 mm, 6 A, gold interface. Every signal wire.</td><td>${rows.filter(r => r.contact === '3-1447221-4').length}</td></tr>
<tr><td>Socket contact, 0.75–1.25 mm² (18–16 AWG)</td><td class="m">TE 3-1447221-3</td><td>Insulation 1.6–2.2 mm, 15 A, gold interface. Supplies, grounds, drive-unit wake.</td><td>${rows.filter(r => r.contact === '3-1447221-3').length}</td></tr>
<tr><td>Cavity plug</td><td class="m">TE 4-1437284-3</td><td>Every unused cavity — the housing is mat-sealed. Part number from Dynam QSG p.2.</td><td>${rows.filter(r => r.contact === 'cavity plug').length}</td></tr>
</tbody></table></div>
<p class="small">Dynam's guide specifies 3-1447221-4 as the contact for all pins. Tin-interface variants exist in the same 1447221 family; the two numbers above are the gold ones verified on te.com. Output ratings per Dynam: 1.5 A per high-side or low-side output, 250 mA per PWM output, 150 mA on the +5 V references. Buy 10 % spare contacts for crimp rejects. Check the insulation OD of the wire you actually buy against the 1.6–1.9 / 2.0–2.2 mm windows — FLRY-B 0.5 ≈ 1.6 mm, 0.75 ≈ 1.9 mm, 1.0 ≈ 2.1 mm, 1.5 ≈ 2.4 mm (too big).</p></section>

<h3>Putting it into RapidHarness</h3>
<section class="conn"><ol style="margin:0;padding-left:20px">
<li><b>Device VCU+.</b> Physical interface: three connectors J1, J2, J3 with the TE part numbers above. Electrical interface: <em>Import ICD</em> with <code>997EV_VCUplus_ICD_RevA.csv</code> (Endpoint,Signal) — that is what the Rev A draft already did.</li>
<li><b>Devices at the far ends.</b> LDU (TE AMPSEAL 776164-1, ICD <code>997EV_LDU_ICD_RevA.csv</code>), FDU (Molex MX150 33472-2001, ICD <code>997EV_FDU_ICD_RevA.csv</code>), fuse box, contactors, pedal, charger, etc. Matching signal names become nets in a System.</li>
<li><b>Harness connections.</b> The support pages list no spreadsheet import for connections, so add each wire with <em>Connections → Create New Connection</em>, From = VCU+ Jx.n, To = far end, Conductor = Wire, and put the wire number (S-51 …) and net in <em>Connection Notes</em>. This sheet is the entry list, one row per crimp, in cavity order.</li>
<li><b>Twisted pairs.</b> Use <em>Twisted with</em> for the three CAN pairs (J2-29/30, 31/32, 33/34).</li>
<li><b>Export.</b> <em>Export Production Data</em> gives the wiring table back for cut lists; the schedule's Measured (mm) column still has to be filled from the car.</li>
</ol></section>
</div>`;

const content = body.replace(/^<title>.*<\/title>\n/, '');
fs.writeFileSync(path.join(here, '997EV_VCUplus_Pinout_RevB.html'),
  `<!doctype html>\n<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>VCU+ Harness Pin-out</title></head><body>\n${content}\n</body></html>\n`);
// artifact body (no doctype/html/head/body — the publisher wraps it)
const scratch = process.env.PINOUT_ARTIFACT_DIR;
if (scratch) fs.writeFileSync(path.join(scratch, 'vcuplus_pinout_revb.html'), body);
console.log(`rows=${rows.length} wired=${rows.filter(r => r.wire).length} plugs=${rows.filter(r => r.contact === 'cavity plug').length}`);
