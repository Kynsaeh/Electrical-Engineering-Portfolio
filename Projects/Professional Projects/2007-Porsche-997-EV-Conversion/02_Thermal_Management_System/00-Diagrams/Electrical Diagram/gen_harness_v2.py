"""EV thermal-management harness ELECTRICAL schematics — corrected & complete.
Relay = box, DIN 72552 pins (30 batt, 87 out, 86 coil+, 85 coil gnd).
Adds: coil suppression diode, EWP main fuse, per-load grounds w/ gauge."""
import schemdraw
import schemdraw.elements as elm

def relay_box(label):
    return elm.Ic(
        pins=[elm.IcPin(name='30', side='left', slot='2/2'),
              elm.IcPin(name='86', side='left', slot='1/2'),
              elm.IcPin(name='87', side='right', slot='2/2'),
              elm.IcPin(name='85', side='right', slot='1/2')],
        edgepadW=1.0, edgepadH=0.6, pinspacing=1.4, label=label)

def load_branch(d, at_pt, name, gnd_awg):
    d.add(elm.Line().right().at(at_pt).length(0.8))
    d.add(elm.Motor().right().label(name, loc='top'))
    d.add(elm.Line().right().length(0.7).label(gnd_awg, loc='bottom', fontsize=8))
    d.add(elm.GroundChassis())

def suppression_diode(d, p86, p85):
    """D1 across relay coil: junction on 86 wire, cathode up, anode to gnd
    (85 is grounded, so 86->gnd is electrically across the coil)."""
    xj = p86[0] - 0.6
    d.add(elm.Dot().at((xj, p86[1])))
    d.add(elm.Line().at((xj, p86[1])).to((xj, p86[1]-0.4)))
    d.add(elm.Diode().up().at((xj, p86[1]-1.6)).length(1.2))
    d.add(elm.Label().at((xj-1.0, p86[1]-1.0)).label('D1\n1N4007', fontsize=9))
    d.add(elm.GroundChassis().at((xj, p86[1]-1.6)))

def vcu_fan_schematic(fname, title, fuse_lbl, pwr_awg, fans, note2):
    with schemdraw.Drawing(file=fname, show=False) as d:
        d.config(fontsize=11)
        k1 = d.add(relay_box('K1\nFAN RELAY').right().anchor('30').at((7.6, 3.0)))
        p30 = k1.absanchors['30']; p86 = k1.absanchors['86']
        p87 = k1.absanchors['87']; p85 = k1.absanchors['85']
        d.add(elm.Label().at((5.5, 6.2)).label(title, fontsize=14))

        # Power: battery -> fuse -> 30
        yrow = p30[1]
        d.add(elm.BatteryCell().up().at((-1.5, yrow-1.0)).length(1.0)
              .label('BATTERY\n12 V', loc='left'))
        d.add(elm.Line().at((-1.5, yrow)).to((1.2, yrow)))
        d.add(elm.Fuse().right().at((1.2, yrow)).length(1.4)
              .label(fuse_lbl + '\nAT BATTERY', loc='top', fontsize=9)
              .label(pwr_awg, loc='bottom', fontsize=9))
        d.add(elm.Line().at((2.6, yrow)).to(p30))
        d.add(elm.Line().at((-1.5, yrow-1.0)).to((-1.5, yrow-1.3)))
        d.add(elm.GroundChassis())

        # VCU drives coil
        vcu = d.add(elm.Ic(pins=[elm.IcPin(name='OUT', side='right', slot='1/1'),
                                 elm.IcPin(name='IN', side='left', slot='1/1')],
                           edgepadW=0.5, edgepadH=0.4, label='VCU')
                    .right().anchor('OUT').at((p86[0]-1.2, p86[1])))
        d.add(elm.Line().at(vcu.absanchors['OUT']).to(p86)
              .label('22 AWG SIG', loc='top', fontsize=9))
        d.add(elm.Line().right().at(p85).length(0.35))
        d.add(elm.GroundChassis())
        suppression_diode(d, p86, p85)

        # Key signal into VCU
        d.add(elm.Line().at(vcu.absanchors['IN'])
              .to((vcu.absanchors['IN'][0]-0.8, p86[1]))
              .label('22 AWG', loc='top', fontsize=9))
        d.add(elm.Dot(open=True).label('KEY\nTERMINAL\nSIGNAL', loc='left', fontsize=9))

        # 87 -> splice -> fans
        d.add(elm.Line().right().at(p87).length(1.0).label(pwr_awg, loc='top', fontsize=9))
        splice = d.here
        d.add(elm.Dot())
        offsets = {2: [1.2, -1.2], 3: [1.8, 0, -1.8]}[len(fans)]
        for name, dy in zip(fans, offsets):
            if dy != 0:
                d.add(elm.Line().at(splice).to((splice[0], splice[1]+dy)))
                load_branch(d, (splice[0], splice[1]+dy), name, pwr_awg)
            else:
                load_branch(d, splice, name, pwr_awg)

        d.add(elm.Label().at((5.5, -1.6))
              .label('NOTES:  1. D1 CLAMPS COIL TRANSIENT — PROTECTS VCU DRIVER.\n'
                     '2. ' + note2 + '\n'
                     '3. EACH FAN GROUNDED SEPARATELY AT CHASSIS — DO NOT SHARE ONE RETURN WIRE.',
                     fontsize=9, halign='left'))

vcu_fan_schematic('motor_fan_schematic_v2.svg',
                  'MOTOR FAN HARNESS — ELECTRICAL SCHEMATIC (REV B)',
                  'F1 20 A', '12 AWG', ['FAN 1', 'FAN 2'],
                  'F1 SIZED FOR 2 FANS ON 12 AWG — CONFIRM FAN CURRENT DRAW BEFORE FINALIZING.')

vcu_fan_schematic('battery_fan_schematic_v2.svg',
                  'BATTERY FAN HARNESS — ELECTRICAL SCHEMATIC (REV B)',
                  'F1 10 A', '14 AWG', ['FAN 1', 'FAN 2', 'FAN 3'],
                  'VERIFY 10 A COVERS ALL 3 FANS RUNNING — 14 AWG FEEDER CARRIES THE SUM.')

# ------------- EWP: main fuse added, key drives coil, D1 suppression -------------
with schemdraw.Drawing(file='ewp_schematic_v2.svg', show=False) as d:
    d.config(fontsize=11)
    k1 = d.add(relay_box('K1\nEWP RELAY').right().anchor('30').at((5.6, 3.0)))
    p30 = k1.absanchors['30']; p86 = k1.absanchors['86']
    p87 = k1.absanchors['87']; p85 = k1.absanchors['85']
    d.add(elm.Label().at((5.0, 6.2)).label('TMS EWP HARNESS — ELECTRICAL SCHEMATIC (REV B)', fontsize=14))

    yrow = p30[1]
    d.add(elm.BatteryCell().up().at((-1.0, yrow-1.0)).length(1.0)
          .label('BATTERY\n12 V', loc='left'))
    d.add(elm.Line().at((-1.0, yrow)).to((0.6, yrow)))
    d.add(elm.Fuse().right().at((0.6, yrow)).length(1.4)
          .label('F0 15 A\nAT BATTERY', loc='top', fontsize=9)
          .label('14 AWG / 3 ft', loc='bottom', fontsize=9))
    d.add(elm.Line().at((2.0, yrow)).to(p30))
    d.add(elm.Line().at((-1.0, yrow-1.0)).to((-1.0, yrow-1.3)))
    d.add(elm.GroundChassis())

    # Coil: key signal direct, with suppression
    d.add(elm.Line().at(p86).to((p86[0]-2.0, p86[1]))
          .label('22 AWG', loc='top', fontsize=9))
    d.add(elm.Dot(open=True).label('KEY\nTERMINAL\nSIGNAL', loc='left', fontsize=9))
    d.add(elm.Line().right().at(p85).length(0.35))
    d.add(elm.GroundChassis())
    suppression_diode(d, p86, p85)

    # 87 -> splice -> fused pump branches
    d.add(elm.Line().right().at(p87).length(0.8))
    splice = d.here
    d.add(elm.Dot())
    for name, flbl, dy in [('EWP 1', 'F1 10 A', 1.2), ('EWP 2', 'F2 10 A', -1.2)]:
        d.add(elm.Line().at(splice).to((splice[0], splice[1]+dy)))
        d.add(elm.Fuse().right().at((splice[0], splice[1]+dy)).length(1.2)
              .label(flbl, loc='top', fontsize=10))
        d.add(elm.Motor().right().label(name, loc='top'))
        d.add(elm.Line().right().length(0.7).label('14 AWG', loc='bottom', fontsize=8))
        d.add(elm.GroundChassis())

    d.add(elm.Label().at((5.0, -1.6))
          .label('NOTES:  1. F0 ADDED — ORIGINAL HAD NO PROTECTION ON BATTERY-TO-RELAY RUN.\n'
                 '2. F1/F2: 10 A PER EWP, DOWNSTREAM OF RELAY (PER ORIGINAL).\n'
                 '3. D1 CLAMPS COIL TRANSIENT AT KEY-OFF.',
                 fontsize=9, halign='left'))

print('done')
