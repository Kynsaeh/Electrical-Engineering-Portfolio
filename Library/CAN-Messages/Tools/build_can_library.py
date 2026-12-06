#!/usr/bin/env python3
"""Build the CAN message library from the original DBC files.

What it does, in order:
  1. Reads the original files in Tesla/Original-Files/ and Dynam-VCU-Plus/.
  2. Sorts every Tesla message into a part folder (Drive-Unit, Charging, ...).
     Each part folder gets one DBC file per original file, and a README that
     lists every message and signal.
  3. Writes a README for the Dynam VCU+ folder and an index for Tesla/.
  4. Writes the small copies in Flipper/ that the Flipper's CAN Tools app can
     load (see FLIPPER_FILES below for why they are small).
  5. Checks its own work and stops with an error if anything is off:
     - every Tesla message lands in exactly one part folder,
     - every part file reloads with the same signals as the original,
     - every Flipper copy decodes random frames to the same values the way
       the CAN Tools app does it, and stays inside the app's limits.

Run it after changing anything in Original-Files/ or in the tables below:
    python Library/CAN-Messages/Tools/build_can_library.py
Needs: pip install cantools
Then copy the result to the Flipper with upload_to_flipper.py.
"""

from __future__ import annotations

import random
import re
import sys
from dataclasses import dataclass
from pathlib import Path

import cantools
from cantools.database.can import Database

ROOT = Path(__file__).resolve().parents[1]  # Library/CAN-Messages
TESLA = ROOT / "Tesla"
FLIPPER = ROOT / "Flipper"
GENERATED_NOTE = (
    "Made by [`Tools/build_can_library.py`]({tools}). Don't edit it by hand: "
    "change the script or the original files and run the script again."
)


@dataclass(frozen=True)
class Source:
    key: str
    path: str  # relative to ROOT
    car: str  # shown in READMEs
    car_tag: str  # used in file names
    tag: str  # file-name suffix that says where the messages came from
    title: str
    url: str


TESLA_SOURCES = [
    Source("model3dbc", "Tesla/Original-Files/model3dbc/Model3CAN.dbc", "Model 3/Y", "model_3",
           "model3dbc", "model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses",
           "https://github.com/joshwardell/model3dbc"),
    Source("opendbc_m3_vehicle", "Tesla/Original-Files/opendbc/tesla_model3_vehicle.dbc", "Model 3",
           "model_3", "opendbc_vehicle", "opendbc (comma.ai), Model 3 vehicle bus",
           "https://github.com/commaai/opendbc"),
    Source("opendbc_m3_party", "Tesla/Original-Files/opendbc/tesla_model3_party.dbc", "Model 3",
           "model_3", "opendbc_party", "opendbc (comma.ai), Model 3 party bus",
           "https://github.com/commaai/opendbc"),
    Source("opendbc_s", "Tesla/Original-Files/opendbc/tesla_can.dbc", "Model S", "model_s",
           "opendbc", "opendbc (comma.ai), Model S", "https://github.com/commaai/opendbc"),
    Source("opendbc_s_pt", "Tesla/Original-Files/opendbc/tesla_powertrain.dbc", "Model S",
           "model_s", "opendbc_powertrain", "opendbc (comma.ai), Model S powertrain bus",
           "https://github.com/commaai/opendbc"),
]
DYNAM = Source("dynam", "Dynam-VCU-Plus/dynam-VCU+.dbc", "Dynam VCU+", "dynam", "",
               "Dynam Labs VCU+ (vendor file)", "https://github.com/dynamlabs/vcu-dbc")

# Part folders, checked in this order: a message goes to the first folder whose
# pattern matches its name (with model3dbc's "ID123" prefix removed). Tesla
# names start with the module that sends them (DI = drive inverter, BMS, PCS =
# charger and DC-DC, CP = charge port, VCFRONT = front body controller, ...).
# The first two rules sort by job instead, so the compressor request that
# VCFRONT sends lands with the compressor.
PARTS = [
    ("Thermal-and-HVAC",
     "A/C compressor, cabin heater, coolant flow, blower and cabin climate.",
     r"^(CMP|CMPD|PTC)|CMPRequest|_coolant$|hvac|_thsStatus"),
    ("Charging",
     "Charge port, onboard charger and DC-DC converter (the PCS), fast charging.",
     r"^(CP|PCS|FC|CC)_|^PCSDCDC|ChargeLine|FastCharge|FCisolation|chargeRequest"),
    ("Battery-and-HV",
     "Battery management (BMS) and HV contactors: pack voltage and current, charge level, "
     "cell and brick limits.",
     r"^(BMS|HVP)|BMS|HVBatt|BattBrick|BrickVoltages|TotalChargeDischarge"),
    ("Drive-Unit",
     "Motors and inverters: torque, speed, temperatures, HV current, oil pump, drive state.",
     r"^(DI|DIR|DIF|DIS)_|^DI|^(Rear|Front|LeftRear|RightRear|PlaidFront)|DriveSystemStatus"
     r"|MaxPowerRating|SystemPower|OilPump"),
    ("Steering-and-Stalks",
     "Steering rack (EPAS), steering angle, the stalks and the gear selector.",
     r"^(EPAS|SCCM|STW|SBW)|Steering|epasControl|GearLever"),
    ("Brakes-and-Stability",
     "ABS and stability control (ESP), iBooster, parking brakes, wheel speeds, motion sensors.",
     r"^(ESP|IBST|EPB|RCM)|Brake|WheelSpeed|WheelAngles|brakeTemps"),
    ("Autopilot-and-Screen",
     "Autopilot (DAS), touchscreen (UI, MCU), parking sensors, GPS.",
     r"^(DAS|UI|MCU|APP|APS|PARK)|Autopilot|GPS|Elevation"),
    ("Body-Controllers",
     "Body controllers (VCFRONT, VCLEFT, VCRIGHT), gateway, security, doors, lights, 12 V, "
     "car configuration, tire pressures.",
     r"^(VCFRONT|VCLEFT|VCRIGHT|VCSEC|GTW|SDM|BODY)|12vBatt|VIN|carConfig|SystemTimeUTC"
     r"|UnixTime|TPMS|(?i:odometer)|DriverSeat"),
]

# The Flipper's CAN Tools app (v1.1) has hard limits, read from its source
# (cantools_app.c): it lists at most 16 files, loads at most 32 signals per
# file, reads lines up to 255 characters, decodes big-endian (@0) signals
# wrongly, ignores multiplexing, and ignores value tables. So each Flipper file
# holds a few messages, little-endian signals only, no multiplexed signals.
# Keep the list at 12 files or fewer so there is room for files made on the
# Flipper itself. Names: letters, digits and "_", at most 31 characters.
FLIPPER_FILES = [
    # (file name, label shown on the Flipper, source key, message names or None for all)
    ("dynam_vcu_plus", "Dynam VCU+ (all but GPS position)", "dynam", None),
    ("tesla_s_du_torque", "Model S LDU: torque, speed, gear", "opendbc_s_pt",
     ["DI_torque1", "DI_torque2"]),
    ("tesla_s_du_state", "Model S LDU: drive state", "opendbc_s_pt", ["DI_state"]),
    ("tesla_3_rdu_torque", "Model 3 rear DU: torque, HV, power", "model3dbc",
     ["ID108DIR_torque", "ID126RearHVStatus", "ID1D8RearTorque", "ID266RearInverterPower"]),
    ("tesla_3_rdu_temps", "Model 3 rear DU: temps, oil pump", "model3dbc",
     ["ID315RearInverterTemps", "ID5D5RearDItemps", "ID5D7RearThermalControl",
      "ID395DIR_oilPump"]),
    ("tesla_3_drive_status", "Model 3: drive status, speed", "model3dbc",
     ["ID118DriveSystemStatus", "ID257DIspeed"]),
    ("tesla_3_battery", "Model 3 battery: V, A, SOC, limits", "model3dbc",
     ["ID132HVBattAmpVolt", "ID292BMS_SOC", "ID352BMS_energyStatus", "ID2D2BMSVAlimits",
      "ID252BMS_powerAvailable"]),
    ("tesla_3_contactors", "Model 3: HV contactors, battery cooling", "model3dbc",
     ["ID20AHVP_contactorState", "ID312BMSthermal"]),
    ("tesla_3_charger", "Model 3 PCS: charger and DC-DC", "model3dbc",
     ["ID204PCS_chgStatus", "ID2B4PCS_dcdcRailStatus", "ID264ChargeLineStatus"]),
    ("tesla_3_compressor", "Model 3 A/C compressor", "model3dbc",
     ["ID281VCFRONT_CMPRequest", "ID227CMP_state", "ID2A8CMPD_state"]),
    ("tesla_3_heater_coolant", "Model 3 cabin heater, coolant", "model3dbc",
     ["ID287PTCcabinHeatSensorStatus", "ID241VCFRONT_coolant"]),
]
FLIPPER_MAX_FILES = 12
FLIPPER_MAX_SIGNALS = 32
FLIPPER_MAX_LINE = 250  # the app's buffer is 256 bytes, including the line ending
FLIPPER_MAX_NAME = 31


# ---------------------------------------------------------------- helpers

def load(source: Source):
    return cantools.database.load_file(ROOT / source.path, strict=False)


def short_name(message_name: str) -> str:
    """Message name without model3dbc's leading "ID" + 3 hex digits."""
    return re.sub(r"^ID[0-9A-Fa-f]{3}", "", message_name)


def part_of(message_name: str) -> str | None:
    key = short_name(message_name)
    for folder, _, pattern in PARTS:
        if re.search(pattern, key):
            return folder
    return None


def num(x) -> str:
    """A number the way a DBC file writes it: 1, 0.25, 1e-06."""
    if x is None:
        return "0"
    x = float(x)
    return str(int(x)) if x.is_integer() else repr(x)


def md_cell(text) -> str:
    return str(text).replace("|", "\\|").replace("\n", " ").replace("\r", "")


def layout(sig) -> str:
    order = "1" if sig.byte_order == "little_endian" else "0"
    sign = "-" if sig.is_signed else "+"
    return f"{sig.start}|{sig.length}@{order}{sign}"


def signal_key(sig):
    return (sig.name, sig.start, sig.length, sig.byte_order, sig.is_signed, sig.scale,
            sig.offset, sig.minimum, sig.maximum, sig.unit or "", sig.multiplexer_ids,
            sig.is_multiplexer, {int(k): str(v) for k, v in (sig.choices or {}).items()})


def rel_link(from_dir: Path, to: Path) -> str:
    return Path(*([".."] * len(from_dir.relative_to(ROOT).parts)), to.relative_to(ROOT)).as_posix()


def write_text(path: Path, text: str):
    """DBC files in cp1252 (what CAN tools expect), READMEs in UTF-8 (what GitHub expects)."""
    path.parent.mkdir(parents=True, exist_ok=True)
    encoding = "cp1252" if path.suffix == ".dbc" else "utf-8"
    path.write_text(text, encoding=encoding, newline="\n")


# ---------------------------------------------------------------- READMEs

def signal_notes(sig) -> str:
    notes = []
    if sig.is_multiplexer:
        notes.append("selects which signals the frame carries")
    if sig.multiplexer_ids:
        ids = ", ".join(str(i) for i in sig.multiplexer_ids)
        notes.append(f"only when {sig.multiplexer_signal} = {ids}")
    if sig.choices:
        items = [f"{int(k)} {v}" for k, v in sig.choices.items()]
        shown = ", ".join(items[:8]) + (", ..." if len(items) > 8 else "")
        notes.append(shown)
    if sig.comment:
        notes.append(sig.comment.strip())
    return md_cell("; ".join(notes))


def message_section(msg) -> str:
    every = f"every {msg.cycle_time} ms" if msg.cycle_time else "send rate not in the file"
    lines = [f"### 0x{msg.frame_id:03X} ({msg.frame_id}) {msg.name}", ""]
    lines.append(f"{msg.length} bytes, {every}, sender in the file: "
                 f"{', '.join(msg.senders) or 'none'}.")
    if msg.comment:
        lines.append(f"Note in the file: {md_cell(msg.comment.strip())}")
    lines += ["", f"<details><summary>{len(msg.signals)} signals</summary>", "",
              "| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |",
              "|---|---|---|---|---|---|---|"]
    for sig in msg.signals:
        rng = "" if sig.minimum is None and sig.maximum is None else \
            f"{num(sig.minimum)} to {num(sig.maximum)}"
        lines.append(f"| {md_cell(sig.name)} | `{md_cell(layout(sig))}` | {num(sig.scale)} | "
                     f"{num(sig.offset)} | {rng} | {md_cell(sig.unit or '')} | "
                     f"{signal_notes(sig)} |")
    lines += ["", "</details>", ""]
    return "\n".join(lines)


def message_table(messages) -> list[str]:
    rows = ["| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |",
            "|---|---|---|---|---|---|"]
    for m in messages:
        every = f"{m.cycle_time} ms" if m.cycle_time else ""
        rows.append(f"| 0x{m.frame_id:03X} | {m.frame_id} | {m.name} | {m.length} | {every} | "
                    f"{len(m.signals)} |")
    return rows


HOW_TO_READ = """\
**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.
"""


def part_readme(folder: str, description: str, groups) -> str:
    here = TESLA / folder
    out = [f"# Tesla: {folder.replace('-', ' ')}", "", description, "",
           GENERATED_NOTE.format(tools=rel_link(here, ROOT / "Tools/build_can_library.py")), "",
           "| File | Car | Taken from | Messages | Signals |", "|---|---|---|---|---|"]
    for src, file_name, messages in groups:
        out.append(f"| [`{file_name}`]({file_name}) | {src.car} | [{src.title}]({src.url}) | "
                   f"{len(messages)} | {sum(len(m.signals) for m in messages)} |")
    out += ["", HOW_TO_READ]
    for src, file_name, messages in groups:
        out += [f"## {src.car}, from {src.title}", "", f"File: [`{file_name}`]({file_name})", ""]
        out += message_table(messages) + [""]
        out += [message_section(m) for m in messages]
    return "\n".join(out).rstrip() + "\n"


def dynam_readme(db) -> str:
    here = ROOT / "Dynam-VCU-Plus"
    out = ["# Dynam Labs VCU+", "",
           "The CAN messages of the Dynam Labs VCU+, the VCU in the 1937 Buick and the 2007 "
           "Porsche 997. [`dynam-VCU+.dbc`](dynam-VCU+.dbc) is Dynam's own file, unchanged, from "
           f"[dynamlabs/vcu-dbc]({DYNAM.url}) (MIT license, [`LICENSE.txt`](LICENSE.txt)). The "
           "Buick dash keeps an identical copy in its `Docs/Vendor-Docs/`.", "",
           "The file gives no bit rate. Dynam says the bus \"is usually 500 kbps\".", "",
           GENERATED_NOTE.format(tools=rel_link(here, ROOT / "Tools/build_can_library.py"))
           + " (This README only; the DBC file is Dynam's.)", "", HOW_TO_READ]
    out += message_table(db.messages) + [""]
    out += [message_section(m) for m in db.messages]
    return "\n".join(out).rstrip() + "\n"


def tesla_index(placed, counts) -> str:
    here = TESLA
    out = ["# Tesla", "",
           "Every Tesla CAN message the community has published as a DBC file, sorted by part. "
           "Each part folder has one DBC file per original file (a Model S message and a Model 3 "
           "message can share an ID, so they are never mixed in one file), and a README that "
           "lists every message and signal.", "",
           GENERATED_NOTE.format(tools=rel_link(here, ROOT / "Tools/build_can_library.py")), "",
           "| Folder | What's in it | Messages | Signals |", "|---|---|---|---|"]
    for folder, description, _ in PARTS:
        msgs = [m for (src, f, ms) in placed.get(folder, []) for m in ms]
        out.append(f"| [{folder}]({folder}) | {description} | {len(msgs)} | "
                   f"{sum(len(m.signals) for m in msgs)} |")
    out += ["", "## Original files", "",
            "Unchanged copies in [`Original-Files/`](Original-Files), each beside its license.", "",
            "| File | Car | Messages | Signals | Source |", "|---|---|---|---|---|"]
    for src in TESLA_SOURCES:
        n_msg, n_sig = counts[src.key]
        out.append(f"| [`{Path(src.path).name}`]({Path(src.path).relative_to('Tesla').as_posix()}) "
                   f"| {src.car} | {n_msg} | {n_sig} | [{src.title}]({src.url}) |")
    out += ["", "In model3dbc the \"sender\" of each message is the bus it was logged on "
            "(VehicleBus or ChassisBus), not the module that sends it.", ""]
    return "\n".join(out)


# ---------------------------------------------------------------- Flipper copies

def flipper_signal_ok(sig) -> bool:
    return sig.byte_order == "little_endian" and not sig.multiplexer_ids


def flipper_text(label: str, messages) -> str:
    lines = ['VERSION ""', "", "NS_ :", "", "BS_:", "", "BU_:", ""]
    for m in messages:
        assert not m.is_extended_frame, f"{m.name}: the app can't match extended IDs"
        lines.append(f"BO_ {m.frame_id} {m.name}: {m.length} Vector__XXX")
        for s in m.signals:
            if not flipper_signal_ok(s):
                continue
            unit = (s.unit or "").replace("\u00b0", "deg").encode("ascii", "replace").decode()
            lines.append(f" SG_ {s.name} : {layout(s)} ({num(s.scale)},{num(s.offset)}) "
                         f"[{num(s.minimum)}|{num(s.maximum)}] \"{unit}\" Vector__XXX")
        lines.append("")
    lines.append(f'CM_ "Vehicle: {label}";')
    return "\n".join(lines) + "\n"


def app_decode(sig, data: bytes) -> float:
    """The CAN Tools app's little-endian decode (decode_extract_raw)."""
    value = int.from_bytes(data, "little")
    raw = (value >> sig.start) & ((1 << sig.length) - 1)
    if sig.is_signed and raw & (1 << (sig.length - 1)):
        raw -= 1 << sig.length
    return raw * float(sig.scale) + float(sig.offset)


def check_flipper_file(name: str, text: str, wanted) -> tuple[int, list[str]]:
    assert re.fullmatch(r"[A-Za-z0-9_]{1,%d}" % FLIPPER_MAX_NAME, name), name
    long_lines = [ln for ln in text.splitlines() if len(ln) > FLIPPER_MAX_LINE]
    assert not long_lines, f"{name}: line too long for the app: {long_lines[0][:60]}..."
    db = cantools.database.load_string(text, database_format="dbc", strict=False)
    n_sig = sum(len(m.signals) for m in db.messages)
    assert n_sig <= FLIPPER_MAX_SIGNALS, f"{name}: {n_sig} signals, the app loads {FLIPPER_MAX_SIGNALS}"
    left_out = []
    rng = random.Random(name)
    for full in wanted:
        small = db.get_message_by_frame_id(full.frame_id)
        kept = {s.name: s for s in small.signals}
        for s in full.signals:
            if s.name not in kept:
                left_out.append(f"{full.name}.{s.name}")
                continue
            # Flipper copies drop value tables and write a missing range as 0|0;
            # everything else must match.
            a, b = list(signal_key(s)[:11]), list(signal_key(kept[s.name])[:11])
            for k in (7, 8):
                a[k], b[k] = a[k] or 0, b[k] or 0
            assert a == b, f"{name}: {s.name} changed: {a} vs {b}"
        for _ in range(200):
            data = bytes(rng.randrange(256) for _ in range(small.length))
            decoded = small.decode(data, decode_choices=False)
            for s in small.signals:
                ours = app_decode(s, data)
                theirs = float(decoded[s.name])
                assert abs(ours - theirs) <= 1e-9 * max(1.0, abs(theirs)), \
                    f"{name}: {s.name} decodes {ours} on the Flipper vs {theirs}"
    return n_sig, left_out


# ---------------------------------------------------------------- main

def main() -> int:
    # 1. Tesla: sort every message into a part.
    placed: dict[str, list] = {}
    counts = {}
    unplaced = []
    dbs = {}
    for src in TESLA_SOURCES:
        db = load(src)
        dbs[src.key] = db
        counts[src.key] = (len(db.messages), sum(len(m.signals) for m in db.messages))
        by_part: dict[str, list] = {}
        for m in db.messages:
            part = part_of(m.name)
            if part is None:
                unplaced.append(f"{src.key}: {m.name}")
            else:
                by_part.setdefault(part, []).append(m)
        for folder, _, _ in PARTS:
            if by_part.get(folder):
                part_slug = folder.lower().replace("-and-", "_").replace("-", "_")
                file_name = f"tesla_{src.car_tag}_{part_slug}_{src.tag}.dbc"
                placed.setdefault(folder, []).append((src, file_name, by_part[folder]))
    if unplaced:
        print("These messages match no part in PARTS; add a pattern:", *unplaced, sep="\n  ")
        return 1
    for src in TESLA_SOURCES:
        n_placed = sum(len(ms) for groups in placed.values() for (s, _, ms) in groups if s is src)
        assert n_placed == counts[src.key][0], f"{src.key}: {n_placed} placed of {counts[src.key][0]}"

    # 2. Part folders: DBC files and READMEs. Old generated files go first.
    for folder, description, _ in PARTS:
        here = TESLA / folder
        for old in list(here.glob("*.dbc")) + list(here.glob("README.md")):
            old.unlink()
        groups = placed.get(folder, [])
        for src, file_name, messages in groups:
            src_db = dbs[src.key]
            sub = Database(messages=messages, nodes=src_db.nodes, buses=src_db.buses,
                           version=src_db.version, dbc_specifics=src_db.dbc, strict=False)
            text = sub.as_dbc_string(shorten_long_names=False, sort_signals=None)
            again = cantools.database.load_string(text, database_format="dbc", strict=False)
            assert [m.name for m in again.messages] == [m.name for m in messages], file_name
            for a, b in zip(messages, again.messages):
                assert (a.frame_id, a.length, a.cycle_time) == (b.frame_id, b.length, b.cycle_time), \
                    f"{file_name}: {a.name} header changed"
                assert [signal_key(s) for s in a.signals] == [signal_key(s) for s in b.signals], \
                    f"{file_name}: {a.name} signals changed"
            write_text(here / file_name, text)
        write_text(here / "README.md", part_readme(folder, description, groups))
    write_text(TESLA / "README.md", tesla_index(placed, counts))

    # 3. Dynam VCU+ README (the DBC itself stays Dynam's file).
    dynam_db = load(DYNAM)
    dbs[DYNAM.key] = dynam_db
    write_text(ROOT / "Dynam-VCU-Plus" / "README.md", dynam_readme(dynam_db))

    # 4. Flipper copies.
    assert len(FLIPPER_FILES) <= FLIPPER_MAX_FILES, "too many Flipper files"
    for old in FLIPPER.glob("*.dbc"):
        old.unlink()
    rows = []
    for name, label, key, wanted_names in FLIPPER_FILES:
        db = dbs[key]
        wanted = db.messages if wanted_names is None else \
            [db.get_message_by_name(n) for n in wanted_names]
        text = flipper_text(label, wanted)
        n_sig, left_out = check_flipper_file(name, text, wanted)
        write_text(FLIPPER / f"{name}.dbc", text)
        ids = ", ".join(f"0x{m.frame_id:03X}" for m in wanted)
        rows.append(f"| `{name}.dbc` | {label} | {ids} | {n_sig} | "
                    f"{md_cell(', '.join(left_out)) or 'none'} |")
    here = FLIPPER
    flipper_readme = [
        "# Flipper copies", "",
        "Small DBC files for the Flipper Zero's **CAN Tools** app (v1.1). The app only reads "
        "files in `/ext/apps_data/can_tools/` on the SD card, so these go there. The full files "
        "stay in the part folders.", "",
        GENERATED_NOTE.format(tools=rel_link(here, ROOT / "Tools/build_can_library.py")), "",
        "| File | Shown on the Flipper as | Message IDs | Signals | Left out |",
        "|---|---|---|---|---|", *rows, "",
        "## Why they're small", "",
        "Limits read from the app's source code (`cantools_app.c`):", "",
        f"- It lists at most **16 files**. There are {len(FLIPPER_FILES)} here, leaving room for "
        "files you make on the Flipper with DBC Maker.",
        "- It loads at most **32 signals** per file and silently drops the rest.",
        "- It decodes **big-endian (`@0`) signals wrongly**, so they are left out.",
        "- It ignores **multiplexing**, so multiplexed signals (the ones that change meaning "
        "with a selector value) would show wrong numbers. They are left out.",
        "- It ignores **value tables**, so a gear shows as `4`, not `D`. Look the names up in "
        "the part folder's README.",
        "- Lines longer than 255 characters get cut, so comments and value tables are not "
        "copied.", "",
        "Every file was checked: 200 random frames per message, decoded the way the app "
        "decodes them, give the same values as cantools.", "",
        "## Typing a CAN ID on the Flipper", "",
        "Type hex with `0x` (`0x106`) or plain decimal (`262`). Don't type a leading zero "
        "without the `x`: `0106` is read as octal, which is 70.", "",
    ]
    write_text(FLIPPER / "README.md", "\n".join(flipper_readme))

    total_msgs = sum(c[0] for c in counts.values())
    total_sigs = sum(c[1] for c in counts.values())
    print(f"Tesla: {total_msgs} messages, {total_sigs} signals, sorted into "
          f"{len([p for p in PARTS if placed.get(p[0])])} part folders.")
    print(f"Dynam VCU+: {len(dynam_db.messages)} messages.")
    print(f"Flipper: {len(FLIPPER_FILES)} files written and checked.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
