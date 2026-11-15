"""1937 Buick Special, 01-Dash: speedometer-drive concept on the Aozora Technical Sketch sheet (ISO A3).

Drawing AZR-BUICK-TS-002, two sheets, drawn from ../Docs/Speedometer-Drive-Recommendation.md and
Speedometer-Drive-Parts-List.md in this folder:
  sheet 1  Drive concept: the stepper on the head's input boss (side view, schematic, dims in mm),
           the control block diagram, firmware behaviour, calibration and support parts.
  sheet 2  Trade study: the options table, torque and speed check, the coin-test gate, the parts
           list with prices, and the open items before ordering.

The sheet, strip and fonts come from the Aozora brand kit; this script imports
Brand/Tools/make_sketch_sheet.py and only draws the content. Outputs land beside this script.

Run from anywhere:
  python "Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash/Electrical/make_speedometer_drive_sheets.py"
Then print the HTML wrappers to PDF with headless Edge (see the Aozora Brand Kit, section 6).
"""
import os, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
PORTFOLIO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", ".."))
AOZORA = os.path.join(PORTFOLIO, "Projects", "Personal-Builds", "01-Projects", "Aozora")
OUT = HERE

spec = importlib.util.spec_from_file_location("sketch", os.path.join(AOZORA, "Brand", "Tools", "make_sketch_sheet.py"))
sk = importlib.util.module_from_spec(spec); spec.loader.exec_module(sk)
NAVY, INK2, GOLD_DEEP, GOLD, LIGHT, line = sk.NAVY, sk.INK2, sk.GOLD_DEEP, sk.GOLD, sk.LIGHT, sk.line
note, notes, balloon, leader, dim_h, dim_v, heading, table = sk.note, sk.notes, sk.balloon, sk.leader, sk.dim_h, sk.dim_v, sk.heading, sk.table

BRACKET = "#e9e0d2"      # light gold: the two custom parts
STEEL = "#dfe5ee"        # bought parts
FILL = "#f4f6f9"         # the head itself

def common_fields(no, title, sheet_no):
    # One drawing number for the concept; the two sheets are 1 OF 2 and 2 OF 2. Client left blank until named.
    return dict(project="1937 BUICK SPECIAL EV", subproject="01 DASH · SPEEDOMETER DRIVE", title=title,
                dwg="BUICK-TS-002", date="2026-11-08", rev="A", scale="NTS",
                sheet=f"{sheet_no} OF 2", units="mm", drawn="Bradley Lim", drawn_date="2026-11-08")

def rect(x, y, w, h, fill, sw=0.25, c=NAVY, rx=0):
    return f'<rect x="{x}" y="{y}" width="{w}" height="{h}" rx="{rx}" fill="{fill}" stroke="{c}" stroke-width="{sw}"/>'

# ---- sheet 1: the drive train, side view ---------------------------------------------------
S = 1.5                     # sheet mm per part mm
OX, OY = 185, 100           # part origin (back face of the head, shaft axis) on the sheet
def P(x, y): return OX + x * S, OY + y * S

def drive_train():
    """Side view in part millimetres: head at the right, motor hanging off its input boss to the left."""
    o = []
    o.append(rect(0, -45, 40, 90, FILL, 0.3))                                   # the head (can), back face at x 0
    o.append(rect(-12, -8, 12, 16, STEEL))                                      # input boss, nominal 15.9 dia
    o.append(rect(-2, -30, 2, 42, BRACKET)); o.append(rect(-64, -30, 64, 2, BRACKET)); o.append(rect(-64, -30, 2, 46, BRACKET))  # bracket: back plate, arm, motor plate
    o.append(rect(-8, -11, 5, 22, STEEL))                                       # nut cut to the boss thread, clamps the bracket
    o.append(rect(-28.02, 26, 28.02, 8, STEEL))                                 # trip-reset knob
    o.append(rect(-103.5, -14, 41.5, 28, STEEL, 0.3))                           # NEMA 11 motor body
    o.append(rect(-110, -5, 6.5, 10, STEEL))                                    # Molex 53253-0670 connector
    o.append(rect(-62, -2.5, 20, 5, STEEL))                                     # motor shaft, 5 dia x 20
    o.append(rect(-42, -4, 8, 8, BRACKET))                                      # shaft adapter, 5 bore to the core
    o.append(f'<path d="M-34,0 C-30,-1.2 -26,1.2 -22,0 S-16,-1.2 -13,0" fill="none" stroke="{GOLD_DEEP}" stroke-width="3.3" stroke-linecap="round"/>')  # core stub, 3.30 dia
    o.append(rect(-13, -1.5, 4, 3, NAVY))                                       # 2.64 square tip in the socket
    for yy in (-11.5, 11.5):                                                    # 4 x M2.5 on 23 mm centres (two shown)
        o.append(line(-63.5, yy, -60.5, yy, 0.5, INK2))
    return f'<g transform="translate({OX} {OY}) scale({S})">{"".join(o)}</g>'

def sheet_001():
    o = [heading("BUICK DASH · SPEEDOMETER DRIVE · STEPPER ON THE HEAD",
                 "SIDE VIEW, SCHEMATIC AT 1.5 MM PER MM · DIMENSIONS IN MM · HEAD DIAMETER AND BOSS THREAD NOT MEASURED · GATE: COIN TORQUE TEST")]
    o.append(drive_train())
    # labels on the parts
    o.append(note(P(20, -36)[0], P(20, -36)[1], "ORIGINAL AC", 2.0, NAVY, "middle", 0.3))
    o.append(note(P(20, -32)[0], P(20, -32)[1] + 1, "SPEEDOMETER HEAD", 2.0, NAVY, "middle", 0.3))
    o.append(notes(P(20, -24)[0] - 27, P(20, -24)[1], ["Input boss on the back face.", "Needle at 0 with no drive.", "Odometer drums broken; mileage", "shown elsewhere (PRD)."], 1.5, 2.8, INK2))
    o.append(note(P(-82.75, 0)[0], P(-82.75, 0)[1] + 0.8, "NEMA 11 STEPPER", 1.8, NAVY, "middle", 0.3))
    o.append(note(P(-82.75, 6)[0], P(-82.75, 6)[1] + 0.8, "SC2818M1504-A", 1.5, INK2, "middle"))
    # dimensions
    x1, y1 = P(-103.5, -14); x2, _ = P(-62, -14)
    o.append(dim_h(x1, x2, y1 - 8, "41.5", y1))
    xs1, ys = P(-62, -2.5); xs2, _ = P(-42, -2.5)
    o.append(dim_h(xs1, xs2, ys - 7, "20", ys))
    xk1, yk = P(-28.02, 34); xk2, _ = P(0, 34)
    o.append(dim_h(xk1, xk2, yk + 8, "28.02 KNOB", yk))
    xm, ym1 = P(-103.5, -14); _, ym2 = P(-103.5, 14)
    o.append(dim_v(ym1, ym2, 13, "28", xm))
    # balloons with leaders
    marks = [(1, (62, 135), P(-82, 14)), (2, (122, 135), P(-38, 4)), (3, (149, 80), P(-24, -1.6)),
             (4, (164, 74), P(-11, -1.5)), (5, (140, 42), P(-30, -30)), (6, (178, 68), P(-5.5, -11)), (7, (128, 145), P(-28.02, 30))]
    for n, (bx, by), (tx, ty) in marks:
        o.append(leader(bx, by, tx, ty)); o.append(balloon(bx, by, n))
    # key, bottom left
    ky = 182
    items = [("STEPPER MOTOR", "Nanotec SC2818M1504-A, NEMA 11, 28 x 28 x 41.5 mm, 5 mm shaft, 1.5 A, 135 mNm holding, 0.14 kg. About 52 mNm at 1,650 rpm on 12 V, the most the head needs for 120 MPH."),
             ("SHAFT ADAPTER (CUSTOM)", "5 mm bore on the motor shaft, grips the 3.30 mm cable core. Design after the boss is measured."),
             ("CORE STUB", "Short length cut from the Pioneer CA-4001 make-up kit. Flexible, so it takes up small misalignment between motor and head."),
             ("SQUARE TIP", "2.64 mm square, staked onto the core with the kit's tool, seated in the head's socket."),
             ("BRACKET (CUSTOM)", "Grips the boss with a nut cut to the boss thread; carries the motor on 4 x M2.5, 23 mm centres, 22 mm pilot. Tie it to the can or enclosure too (0.14 kg, vibration)."),
             ("INPUT BOSS", "Thread not measured. Common: 15.9 mm x 1.41 pitch (5/8-18, modern) or 19.05 mm x 1.27 (3/4-20, pre-1964)."),
             ("TRIP-RESET KNOB", "Sticks out 28.02 mm from the can's back face. The bracket must clear it.")]
    yy = ky
    for i, (h, body) in enumerate(items):
        o.append(balloon(17, yy - 0.8, i + 1, 2.3))
        o.append(note(22, yy, h, 1.9, NAVY, ls=0.3))
        lines = sk.wrap(body, 108, 1.5)
        o.append(notes(22, yy + 3.2, lines, 1.5, 2.7, INK2))
        yy += 3.2 + len(lines) * 2.7 + 3.0
    # middle column: firmware and calibration
    mx, my = 138, 182
    o.append(note(mx, my, "WHAT THE FIRMWARE DOES", 1.9, NAVY, ls=0.3))
    o.append(notes(mx, my + 3.4, ["1 At power-up, motor off: set current, StealthChop and direction.",
                                   "2 CAN speed to input rpm (turns per mile), then to the driver's speed value.",
                                   "3 Ramp that value in small steps; the chip has no ramp and a jump stalls the motor.",
                                   "4 Motor off at 0 MPH (needle must fall back by itself: not checked yet).",
                                   "5 Follow the PRD's rule when CAN data goes stale.",
                                   "6 Optional: read the stall flag (DIAG) and report a jammed head."], 1.5, 2.8, INK2, width=108))
    cy = my + 3.4 + 7 * 2.8 + 6
    o.append(note(mx, cy, "CALIBRATION · ONE NUMBER IN FIRMWARE", 1.9, NAVY, ls=0.3))
    o.append(notes(mx, cy + 3.4, ["rpm = MPH x turns per mile / 60   (200 full steps per turn, so the step rate sets rpm exactly)",
                                   "Bench: command a known rpm, read the needle, at about 20, 40, 60, 80, 100 and 120 MPH.",
                                   "Points agree: store one turns-per-mile number. Needle off at some speeds: store the table",
                                   "and interpolate. In the car: CAN speed to rpm to step rate."], 1.5, 2.8, INK2, width=108))
    # right column: control block diagram
    bx, bw, bh = 268, 58, 9.5
    blocks = [("VEHICLE CAN BUS", "road speed"), ("CAN TRANSCEIVER", "already in the PRD"), ("ESP32 · DASH BOARD", "already in the PRD"),
              ("TMC2209 DRIVER", "new · UART, 2 A RMS"), ("NANOTEC SC2818M1504-A", "NEMA 11 stepper")]
    labels_between = ["CAN H / CAN L", "RX / TX", "UART TX+RX · EN (pull-up) · DIAG (opt.)", "coil A, coil B"]
    y = 36
    for i, (t, sub) in enumerate(blocks):
        new = i >= 3
        o.append(rect(bx, y, bw, bh, BRACKET if new else LIGHT, 0.3, NAVY, 1))
        o.append(note(bx + bw / 2, y + 4.2, t, 1.6, NAVY, "middle", 0.25))
        o.append(note(bx + bw / 2, y + 7.6, sub, 1.3, INK2, "middle"))
        if i < 4:
            ay = y + bh
            o.append(line(bx + bw / 2, ay, bx + bw / 2, ay + 9, 0.3))
            o.append(f'<path d="M{bx + bw/2 - 1.2},{ay + 7.4} L{bx + bw/2},{ay + 9} L{bx + bw/2 + 1.2},{ay + 7.4}" fill="none" stroke="{NAVY}" stroke-width="0.3"/>')
            o.append(note(bx + bw / 2 + 2.5, ay + 5.6, labels_between[i], 1.3, INK2))
        y += bh + 9
    # 12 V feed into the driver
    dy = 36 + 3 * (bh + 9)
    o.append(rect(334, dy, 24, bh, LIGHT, 0.3, NAVY, 1))
    o.append(note(346, dy + 4.2, "12 V FEED", 1.5, NAVY, "middle", 0.25)); o.append(note(346, dy + 7.6, "after protection", 1.2, INK2, "middle"))
    o.append(line(334, dy + bh / 2, bx + bw + 1.6, dy + bh / 2, 0.3))
    o.append(f'<path d="M{bx + bw + 3.2},{dy + bh/2 - 1.2} L{bx + bw + 1.6},{dy + bh/2} L{bx + bw + 3.2},{dy + bh/2 + 1.2}" fill="none" stroke="{NAVY}" stroke-width="0.3"/>')
    o.append(note(262, y + 2, "Shaded blocks are new. The chip's limit is 29 V, so the feed comes after the board's input protection.", 1.3, INK2))
    # right column notes
    rx, ry = 254, 140
    o.append(note(rx, ry, "TMC2209 SUPPORT PARTS", 1.9, NAVY, ls=0.3))
    o.append(notes(rx, ry + 3.4, ["100 uF low-ESR + 100 nF at the motor supply pin.", "22 nF (50 V) and 100 nF for the charge pump.",
                                   "2.2 to 4.7 uF ceramic on the internal 5 V regulator.", "Two 150 mOhm sense resistors (film, 0.5 W): 1.35 A RMS cap.",
                                   "1 kOhm from ESP32 UART TX to the one-wire serial pin."], 1.5, 2.8, INK2, width=104))
    ey = ry + 3.4 + 6 * 2.8 + 4
    o.append(note(rx, ey, "DRIVER SETTINGS", 1.9, NAVY, ls=0.3))
    o.append(notes(rx, ey + 3.4, ["StealthChop, 1.0 to 1.2 A RMS. Stay under 1.4 A RMS (PCB heat).", "SpreadCycle above a speed threshold only if it skips near the top.",
                                   "Listen at 30 MPH (about 410 rpm) and 60 MPH (about 825 rpm).", "Parked: current off, no heat or hum."], 1.5, 2.8, INK2, width=104))
    by_ = ey + 3.4 + 5 * 2.8 + 4
    o.append(note(rx, by_, "BENCH BEFORE OUR BOARD EXISTS", 1.9, NAVY, ls=0.3))
    o.append(notes(rx, by_ + 3.4, ["ESP32 dev board + BIGTREETECH TMC2209 V1.3 module + the motor, 12 V supply with 100 uF across the motor supply. Type speeds in over USB; CAN not needed at first. Under 1 A from the supply."], 1.5, 2.8, INK2, width=104))
    gy = by_ + 3.4 + 5 * 2.8 + 3
    o.append(rect(rx, gy - 3.6, 104, 11, BRACKET, 0.3, GOLD_DEEP, 1))
    o.append(note(rx + 2, gy, "GATE BEFORE ORDERING", 1.9, NAVY, ls=0.3))
    o.append(notes(rx + 2, gy + 3.2, ["Coin torque test about 20 g or less at 100 mm (20 mNm): at least 2x margin at 1,650 rpm on 12 V."], 1.4, 2.6, NAVY, width=100))
    f = common_fields(1, "SPEEDO DRIVE · CONCEPT", 1)
    return sk.sheet(420, 297, False, "A3", "".join(o), f, notice=sk.NOTICE_OPEN), "AZR-BUICK-TS-002-1_Speedometer-Drive-Concept_A3"

# ---- sheet 2: trade study, gate, parts -----------------------------------------------------
def sheet_002():
    o = [heading("BUICK DASH · SPEEDOMETER DRIVE · TRADE STUDY AND PARTS",
                 "OPTION A RECOMMENDED · PRICES AS FOUND 2026-11-06, SEARCH-LISTING PRICES NOT CONFIRMED ON SELLER PAGES · OUR BOARD READS SPEED FROM CAN IN EVERY OPTION")]
    o.append(note(14, 30, "RECOMMENDATION", 1.9, NAVY, ls=0.3))
    o.append(notes(14, 33.4, ["Spin the original AC speedometer head with a Nanotec SC2818M1504-A NEMA 11 stepper (EUR 44.30), driven by a TMC2209 on our dash board and mounted on the head's input boss. "
                              "Enough torque (about 52 mNm at 1,650 rpm on 12 V, the most the head needs for 120 MPH), no extra box, calibration lives in firmware, and one plug stays one plug (NFR-5). "
                              "The bought parts come to under $100; the bracket and shaft adapter are custom and not costed. Order only after the coin torque test passes."], 1.5, 2.8, INK2, width=340))
    # options
    y = 47
    o.append(note(14, y, "OPTIONS", 1.9, NAVY, ls=0.3))
    svg, y = table(14, y + 2.2, [64, 60, 66, 44, 106], [
        ["OPTION", "PRICE", "CALIBRATION", "ONE PLUG (NFR-5)?", "WHEN IT WINS"],
        ["A. Nanotec stepper on the head (RECOMMENDED)", "Under $100 bought parts, plus 2 custom parts", "Firmware: one turns-per-mile number, or a table", "Yes: motor rides on the head inside the cluster", "Coin test 20 g or less at 100 mm"],
        ["B. Dakota Digital ECD-200BT-1", "$380 (Firebird Central, BJ's Offroad)", "Presets 4,000 to 128,000 pulses per mile, or AutoCal. Only box with a documented direction setting", "Only if the 140 x 89 x 51 mm box mounts on the cluster; 914 mm cable", "Head over 40 g, or a proven unit is wanted"],
        ["C. Faulhaber 2232S012BX4 SC brushless, built-in speed controller", "Not confirmed: listings GBP 133 to 304, one marks it discontinued", "Firmware, same as A", "Yes", "The stepper fails the noise test on the bench"],
        ["D. SpeedHut SpeedBox / Classic Instruments CI Drive", "$355 to 395 / $484 to 487 (dealer listings, not reopened)", "Pulse input; GPS antenna for the first calibration", "Same issue as B", "Direction not documented, so B comes first"]])
    o.append(svg)
    # torque and speed, coin gate
    y += 9
    o.append(note(14, y, "TORQUE AND SPEED CHECK · 12 V, 1.5 A", 1.9, NAVY, ls=0.3))
    svg, y1 = table(14, y + 2.2, [42, 56, 58], [
        ["INPUT RPM", "MPH AT 825 TURNS PER MILE", "MOTOR TORQUE (mNm)"],
        ["500", "36", "125"], ["1,000", "73", "82"], ["1,650", "120", "52"]])
    o.append(svg)
    o.append(notes(14, y1 + 4, ["Torque read off Nanotec's published curve on Nanotec's own drive. On 24 V the same motor gives about 101 mNm at 1,650 rpm.",
                                "The MPH column assumes the upper bound of 825 turns per mile; the real head may need fewer rpm. Back EMF at 1,650 rpm is about 7.8 V RMS per coil, close to the 12 V supply, which is why 24 V roughly doubles top-end torque."], 1.4, 2.6, INK2, width=156))
    o.append(note(180, y, "COIN TEST GATE · STARTING TORQUE WITH THE NEEDLE AT 0", 1.9, NAVY, ls=0.3))
    svg, y2 = table(180, y + 2.2, [40, 36, 98], [
        ["COIN AT 100 MM", "TORQUE", "WHAT TO DO"],
        ["20 g or less", "20 mNm or less", "Order the Nanotec. At least 2x margin, even with the driver set below 1.5 A"],
        ["20 to 40 g", "20 to 40 mNm", "Thin margin. Choose a 24 V motor supply, a bigger motor, or the Dakota box"],
        ["Over 40 g", "Over 40 mNm", "Dakota box or a bigger motor"]])
    o.append(svg)
    o.append(notes(180, y2 + 4, ["Running torque is checked once a motor is on the bench: spin the head at 1,650 rpm and turn the driver current down until it skips. Clean at half current means at least 2x margin."], 1.4, 2.6, INK2, width=174))
    # parts
    y = max(y1, y2) + 22
    o.append(note(14, y, "PARTS LIST AND PRICES", 1.9, NAVY, ls=0.3))
    svg, y = table(14, y + 2.2, [86, 66, 40, 12, 30, 106], [
        ["PART", "PART NUMBER", "SELLER", "QTY", "UNIT PRICE", "PRICE STATUS"],
        ["Stepper motor: NEMA 11, 28 x 28 x 41.5 mm, 5 mm shaft, 1.5 A, 135 mNm holding, 0.14 kg", "Nanotec SC2818M1504-A", "Nanotec (EU shop)", "1", "EUR 44.30", "Confirmed on Nanotec's page; US shop and shipping not checked"],
        ["Driver chip on the dash board: 2 A RMS, 2.8 A peak, UART", "Analog Devices TMC2209-LA-T", "Digi-Key or LCSC", "1", "About $2.50 to 3", "Search listings only; seller pages blocked automated reading"],
        ["Bench driver module, for testing before our board exists", "BIGTREETECH TMC2209 V1.3", "BIQU", "1", "About $7", "Search listing only"],
        ["Motor plug, mates the motor's Molex 53253-0670", "Molex 51065-0600 housing + 4 x 50212-8000 contacts", "Digi-Key or Mouser", "1 set", "Not priced (cents)", "Part numbers from Nanotec's drawing"],
        ["Square drive tip: 3.30 mm cable core, 3,048 mm long, tip, washer, staking tool", "Pioneer CA-4001 make-up kit", "Lord Co.", "1", "CAD 16.09", "Confirmed; page doesn't state the tip size. Eckler's similar kit states a 2.64 mm square end"],
        ["Shaft adapter, 5 mm bore to the cable core", "Custom", "Machined", "1", "Not costed", "Design after the boss is measured"],
        ["Motor bracket on the input boss", "Custom", "Machined or printed", "1", "Not costed", "Waits on the boss thread"]])
    o.append(svg)
    o.append(note(14, y + 4, "The TMC2240 driver chip (about $6.60 in listings) is the step up if the head needs more current than the TMC2209 can give.", 1.4, INK2))
    # open items
    y += 12
    o.append(note(14, y, "OPEN ITEMS BEFORE ORDERING", 1.9, NAVY, ls=0.3))
    items = ["[ ] Coin torque test: the gate for ordering (thresholds above).",
             "[ ] Boss thread: outside diameter and pitch, for the bracket nut.",
             "[ ] Needle return: spin the head, stop it, see whether the needle falls to 0 by itself. If so the motor can be switched off when parked.",
             "[ ] Temperature: Nanotec rates the motor for -20 to 50 C ambient. Check against a summer interior and freezing-weather use.",
             "[ ] Prices to confirm: Nanotec's US shop and shipping; the TMC2209 chip and module.",
             "[ ] Mileage: the head's odometer drums are broken and the PRD's new drum counters would go. Where mileage shows is the owner's call."]
    o.append(notes(14, y + 3.4, items[:3], 1.5, 2.8, INK2, width=164))
    o.append(notes(186, y + 3.4, items[3:], 1.5, 2.8, INK2, width=168))
    f = common_fields(2, "SPEEDO DRIVE · OPTIONS", 2)
    return sk.sheet(420, 297, False, "A3", "".join(o), f, notice=sk.NOTICE_OPEN), "AZR-BUICK-TS-002-2_Speedometer-Drive-Trade-Study_A3"

if __name__ == "__main__":
    for fn in (sheet_001, sheet_002):
        svg, base = fn()
        sk.render(svg, os.path.join(OUT, base), 420, 300)
        print("wrote", base)
