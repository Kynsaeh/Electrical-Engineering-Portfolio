# Tesla Model S LDU resource links

Links for the Tesla Model S/X Large Drive Unit (LDU), 2012–2020. All links checked 2026-09-29.

**Summary:** Tesla's free service manual covers the LDU's mechanical side: bolts, torques, fluids and the HV cables. Tesla publishes nothing on its wiring for 2012–2020 cars. Every LDU pin assignment comes from the community and is **UNVERIFIED**. Only TE, the connector maker, confirms the connector part numbers.

## 1. Tesla service manual (from Tesla, free, no login)
- Model S service manual 2012–2020, index (the LDU is under "40 - REAR DRIVE UNIT"): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/
- Model X service manual 2015–2020: https://service.tesla.com/docs/ModelX/ServiceManual/en-us/
- LDU remove and install (torques 140/130/90/22/8 Nm; special tools 1016841-00-C and 1498673-00-A): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-A3176FC5-380C-4678-8E0D-F7B030502F10.html
- LDU inverter isolation check (names the "inverter low voltage connector" but gives no part number; 500 V test): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-81F2B664-5D5D-4258-9579-05DA0FF9B161.html
- HV harness, LDU to high-voltage junction box (9 Nm): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-6AFB4AB1-3648-438E-AE01-C4F53C6C56C0.html
- Gearbox fluid (28 Nm plugs; fill by volume): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-7ED07F28-E892-4F9E-97D0-8635DD074C23.html
- Fluid capacities (LDU gearbox 1,400 ml): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-A4D1B83A-926F-43ED-BC0F-A29553D98585.html
- Fluids (SK 212-B or KAF1 V1.2; coolant is 50/50 ethylene glycol): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-34CF7B53-7A0E-4BF6-A9A7-05C05B34FABC.html
- Side motor mount (90 / 22 Nm): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-5A1373F9-D6A6-49F7-AE3A-F528C960FA71.html
- LDU bushing: https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-7933C5BF-9B24-47CF-8BD7-5EBCE3471B57.html
- Ground strap: https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-3592BC06-AE6B-4D9A-8315-09FD2C901F24.html
- Motor speed sensor: https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-2CC5304C-FEB1-4D3D-AA01-FB3EDFCD16C9.html
- Rear half-shaft, LH (hub nut 245 Nm): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-8157BE06-A88F-4D10-A225-C2E381B98B7B.html
- Drive-unit number label (how Tesla identifies a unit): https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-33D0BFE5-316F-487B-9E5E-F820756DED6F.html
- ⚠️ The "Oil Pump - Rear Drive Unit" page is for the **small** drive unit, not the LDU: https://service.tesla.com/docs/ModelS/ServiceManual/en-us/GUID-CE39DEE0-A333-458A-8D01-DC8F8401E095.html
- Electrical Reference: starts at 2021 builds, so it has **nothing for the LDU**: https://service.tesla.com/docs/ModelS/ElectricalReference/
- Parts catalogue (EPC; needs an account): https://epc.tesla.com/
- Owner's manual p.140, third-party copy (9.73:1 ratio, 16,000 rpm): https://www.manualslib.com/manual/913720/Tesla-Model-S.html?page=140

## 2. Connector: TE part pages (from TE)
Only community sources link these parts to the LDU, so treat that link as UNVERIFIED.
- 770680-1, AMPSEAL 23-way plug housing: https://www.te.com/en/product-770680-1.html
- 770520-1, socket contact, tin, 20–16 AWG: https://www.te.com/en/product-770520-1.html
- 770520-3, the same contact in gold: https://www.te.com/en/product-770520-3.html
- 444046-1, 4-way encoder plug (TE lists it as "Active, not currently available"): https://www.te.com/en/product-444046-1.html

## 3. Pinouts and wiring (all NON-VENDOR / UNVERIFIED)
The stock-board pin map and the openinverter pin map differ on pins 3, 6, 7, 8, 14, 21 and 23. The wiki table is copied from Damien Maguire's sheet, so the two don't confirm each other.
- openinverter wiki LDU page, the main reference: https://openinverter.org/wiki/Tesla_Model_S/X_Large_Drive_Unit_(%22LDU%22)
- Same page as raw text, if the bot check blocks you: https://openinverter.org/wiki/index.php?title=Tesla_Model_S/X_Large_Drive_Unit_(%22LDU%22)&action=raw
- Damien Maguire's AMPSEAL pinout V2 (PDF): https://github.com/damienmaguire/Tesla-Drive-Unit/blob/master/AMPSEAL_PINOUT_NEW_V2.pdf
- LDU wiring diagram: https://github.com/damienmaguire/Tesla-Drive-Unit/blob/master/LDU_Wiring_diagram_A3.pdf
- Wiring diagrams folder: https://github.com/damienmaguire/Tesla-Drive-Unit/tree/master/Wiring_Diagrams
- Encoder-plug to 23-way mapping (forum post): https://openinverter.org/forum/viewtopic.php?p=1026#p1026
- Thermistor resistance vs temperature table: https://github.com/damienmaguire/Tesla-Drive-Unit/blob/master/temp_resistance_ldu.ods
- Dynam Labs VCU+ quick start guide (LDU wiring on pp. 10–11): https://dynamlabs.com/docs/Dynam_Labs_VCU_Quick_Start_Guide.pdf
- EV Controls T-2C manual (section 6.3 covers LDU wiring): https://ev-controls.com/wp-content/uploads/2020/12/EVControlsT2CManual_Current.pdf
- AEM LDU board install manual: https://documents.holley.com/30-8402_30-8410_installation_instructions.pdf
- EV West LDU/T-2C system schematic: https://evwest.com/support/Tesla_LDU_Core_Schematic_1.0.pdf
- Stock inverter CAN decodes (what the inverter sends, not how to command it):
  - https://github.com/commaai/opendbc/blob/master/opendbc/dbc/tesla_powertrain.dbc
  - https://github.com/thezim/DBCTools/blob/master/Samples/tesla_models_awd.dbc

## 4. Controllers
**Keep Tesla's logic board (the inverter gets reflashed):**
- Dynam Labs VCU+, $3,499: https://dynamlabs.com/vcu
- Dynam Labs documentation: https://dynamlabs.com/documentation
- EV Controls T-2C, $2,699: https://www.ev-controls.com/product/ev-controls-t2c/
- Revolt Systems T-2C LDU kit, $3,699 with harness: https://revoltsystems.com/t2c-ldu-kit/

**Replace the logic board, open source:**
- openinverter shop board (€350, 3 in stock on 2026-09-29; Wi-Fi not fitted): https://openinverter.org/shop/index.php?route=product/product&product_id=64
- Hardware, V1–V4b (dormant since 2020): https://github.com/damienmaguire/Tesla-Drive-Unit
- Hardware, V5/V6 fork: https://github.com/jsphuebner/Tesla-Drive-Unit/tree/master/V6
- Firmware stm32-sine, `HW_TESLA` variant, v5.40.R: https://github.com/jsphuebner/stm32-sine/releases
- Setup FAQ: https://openinverter.org/wiki/Tesla_Setup_FAQ
- CAN control: https://openinverter.org/wiki/CAN_communication
- Main LDU support forum thread: https://openinverter.org/forum/viewtopic.php?t=76
- Throttle safety thread (the June 2024 change adding a 10 kΩ throttle resistor): https://openinverter.org/forum/viewtopic.php?t=5075
- Damien Maguire's board walkthrough video: https://www.youtube.com/watch?v=ZvlzGm709zg
- Westside EV openinverter kit, from $360: https://www.westside-ev.com/store/p/build-your-own-tesla-ldu-openinverter-kit

**Replace the logic board, AEM (needs an AEM VCU):**
- Stealth EV, 30-8402, $961: https://stealthev.com/product/aem-tesla-large-drive-unit-ldu-control-board/
- Westside EV, 30-8402 / 30-8410: https://www.westside-ev.com/store/p/aem-tesla-sldu-ldu-control-board-30-8410
- ⚠️ AEM's manual calls 30-8402 the **Base** board, but Rywire and Fuel2Electric call it a "P" board. Check with AEM before buying.

**No LDU products:** EVBMW has stopped selling LDU boards. Ingenext has nothing for the LDU.

## 5. Kits, parts and used units
- Westside EV controller comparison (sizes, variants, coolant paths): https://www.westside-ev.com/tesla-drive-units
- Westside EV ready-to-run Sport LDU, from $6,650: https://www.westside-ev.com/store/p/ready-to-run-tesla-large-drive-unit
- EV West LDU starter kit, $11,900: https://evwest.com/tesla-model-s-drive-unit-starter-kit-ev-controls-t2-c-controller
- EV West Porsche 911 LDU kit (air-cooled cars only, so not a direct fit for a 997): https://evwest.com/evw-tsla-911-porsche-911-ev-conversion-kit-tesla-large-drive-unit-ev-conversion-package-ldu-motor-controller-throttle-stub-axles-motor-mounts-battery-boxes
- EV West 930 stub axle kit, $1,950 (not checked for 997 fit): https://www.evwest.com/catalog/product_info.php?products_id=528
- Westside EV openinverter harness, $99: https://www.westside-ev.com/store/p/open-inverter-wiring-harness-for-tesla-model-sx-large-drive-unit-rear
- EVshop.eu 23-pin mating plug (titled "Molex", but it is the TE part): https://evshop.eu/en/controller-accessories/360-23-pin-molex-for-tesla-large-drive-unit.html
- Fellten HV cable gland: https://shop.fellten.com/shop/lduhvcg-ldu-high-voltage-cable-gland-12803
- Fellten reverse-rotation oil pump housing (needed if the LDU runs backwards): https://shop.fellten.com/shop/ldurdop-tesla-ldu-reverse-drive-oil-pump-replacement-12881
- Revolt coolant bypass kit, $299: https://revoltsystems.com/tesla-large-drive-unit-ldu-coolant-bypass-kit-the-achilles-seal-fix/
- Gruber rebuilt Sport LDU, about $5,600: https://grubermotors.com/product/rebuilt-large-drive-units-ldu/
- J&J Auto Wrecking, used LDU about $3,700: https://jandjautowrecking.com/collections/tesla-parts
- ampREVOLT driveshaft adapter: https://amprevolt.com/products/driveshaft-adapter-tesla

## 6. CAD, mechanical and rebuild (community / vendor, UNVERIFIED)
- GrabCAD LDU model (the one the openinverter wiki recommends; free login): https://grabcad.com/library/tesla-rear-drive-unit-1
- Dimension sketch from a 3D scan: https://www.diyelectriccar.com/threads/tesla-large-drive-unit-dimensions.191578/
- Half-shaft spline measurements: https://www.diyelectriccar.com/threads/tesla-half-shaft-spline-dimensions.208500/
- Drive-shaft interchangeability thread: https://openinverter.org/forum/viewtopic.php?t=587
- Porsche 911/914 subframe thread: https://www.diyelectriccar.com/threads/tesla-drive-unit-subframes-for-porsche-911-and-914.208040/
- Porsche 996 Tesla swap thread: https://www.diyelectriccar.com/threads/porsche-911-996-tesla-swap.205641/
- TeslaLDU rebuild guide: https://sites.google.com/view/teslaldu/rebuid-model-sx
- TeslaLDU parts (seal and bearing numbers): https://sites.google.com/view/teslaldu/parts
- Coolant-leak failure explainer: https://www.willmyteslaleak.com/ldu.html
- Checks before buying a used LDU: https://openinverter.org/forum/viewtopic.php?t=4845

## Dead links
- Zero EV reverse oil pump page: use Fellten's page above instead.
- Fellten stub-axle drawing: 404.
- E-Muscle Cars: store closed.
- Electrified Garage "upgraded LDU": 404.
- 057tech.com: no longer resolves.
- Fix Your Tesla forum: connection fails.

## Nothing found covers
- A Tesla-published pinout for the 2012–2020 LDU.
- The LDU inverter's part number.
- LDU coolant flow, pressure or port-size requirements.
- An install write-up specific to a 997.

Sellers' Base/Sport labels on part numbers contradict each other. The only reliable way to identify a unit is Tesla's drive-unit label, looked up in the EPC.
