# Automotive harness wire colour codes, and what the Black Moon shifter harness should adopt

Researched 2026-09-24 for the Rev A gear selector harness. Short version: no standards body mandates a circuit-to-colour code for 12 V vehicle wiring. DIN 72552 numbers terminals, not wires [1][3]; the German colour standard DIN 72551-7 defines the colours and stripe designs a cable may have, and the circuit assignments (brown = ground, red = terminal 30) are OEM and Bosch-era convention [2][7]. Japan's JIS C 3406 defines eight base colours, their letter symbols and the base-then-stripe notation, and the harness colour code sits in JASO D607, which I could not read [10][12]. SAE J1128 and J1127 qualify cable, not colour [18][19][20]. ISO 6722-1 and ISO 19642-1 only list recommended colours and leave the rest to customer and supplier [27][28]. The one colour that is law is orange for high-voltage cables outside an enclosure: UNECE R100 5.1.1.5.3, FMVSS 305 S5.4.1.2 and ISO 6469-3 clause 6.2 all say it [30][32][33]. Everything else in this file is house convention, and the last section proposes ours.

Every claim is tagged with a bracketed source number. **?** marks a claim I could not confirm from a primary source, with a note on what would confirm it.

## Sources

Primary = the standards body, the OEM's own publication, or the standard's text. Secondary = a reproduction, a manufacturer note, a club or enthusiast site, a catalogue reseller, or a search summary.

| # | Source | Type |
| --- | --- | --- |
| 1 | DIN 72552-2:2014-07, Terminal markings for vehicles, Part 2: Codes, DIN Media catalogue, https://www.dinmedia.de/en/standard/din-72552-2/205509508 | Primary (catalogue scope) |
| 2 | DIN 72551-7:2014-12, Road vehicles, Low-tension cables, Part 7: Colours and colour marking, DIN Media catalogue, https://www.dinmedia.de/en/standard/din-72551-7/220988632 | Primary (catalogue scope) |
| 3 | Wikipedia, DIN 72552, https://en.wikipedia.org/wiki/DIN_72552 | Secondary (pointer only) |
| 4 | Volkswagen SSP 269, Data exchange on the CAN bus, https://www.volkspage.net/technik/ssp/ssp/SSP_269_d1.pdf | Primary (OEM technical publication, unofficial host) |
| 5 | VW Golf workshop manual, Repairs to CAN bus wiring, https://www.vwgolf.org/repairs_to_can_bus_wiring-2839.html | Secondary (OEM manual reproduction) |
| 6 | T3-Pedia, Kabelfarben Kurzbezeichnungen in Schaltplaenen, https://www.t3-pedia.de/index.php?title=Kabelfarben_Kurzbezeichnungen_in_Schaltpl%C3%A4nen | Secondary |
| 7 | kewet.de, Kabelfarben nach DIN 72551, https://www.kewet.de/technik2/normen/kabelfarben/index.htm | Secondary |
| 8 | w220.wiki, WIS 82.00 Electrical System, Body, General (Mercedes WIS legend reproduced), https://w220.wiki/WIS_82.00_Electrical_System,_Body,_General | Secondary (OEM legend reproduction) |
| 9 | bmwmotorcycletech.info, Wires and codes, https://bmwmotorcycletech.info/wires&codes.htm | Secondary |
| 10 | JIS C 3406:1993, Low-voltage cables for automobiles, full text, https://kikakurui.com/c3/C3406-1993-01.html | Primary text (unofficial host) |
| 11 | JSA Webdesk catalogue, JIS C 3406:1993, https://webdesk.jsa.or.jp/books/W11M0090/index/?bunsyo_id=JIS+C+3406%3A1993 | Primary (catalogue) |
| 12 | JASO D607-1999, Automotive parts, Colour code for wiring harness, https://www.scribd.com/document/501267963/ | Primary document, unofficial host, body not readable |
| 13 | GlobalSpec catalogue, JASO D611, https://standards.globalspec.com/std/10048497/jaso-d611 | Secondary (catalogue) |
| 14 | Toyota, All Models Wire Colour Table, Translations, AIM 005 404-1 rev 1 (2023), https://www.toyota-tech.eu/aimuploads/493081a0-85f8-4f0b-92a0-fb6721ef0448/TOYOTA_Wire_Colour_Table_Translations_AIM_005_404_1.pdf | Primary (OEM) |
| 15 | Toyota 1978 FJ40 wiring diagram (colour code note), https://www.ih8mud.com/tech/pdf/fj40_wiring_diagram.pdf | Secondary (OEM diagram reproduction) |
| 16 | Toyota 2004 Prius EWD555U, Multiplex Communication System, CAN bus, p.74, https://share.qclt.com/ (Wiring Manual/04priuse/systemci/014mcsca.pdf) | Secondary (OEM diagram reproduction) |
| 17 | Nissan Sentra service manual, How to read wiring diagrams, https://b17.nisentra.com/description-359.html | Secondary (OEM manual reproduction) |
| 18 | SAE J1128_202508, Low Voltage Primary Cable, https://www.sae.org/standards/j1128_202508-low-voltage-primary-cable | Primary (catalogue scope) |
| 19 | SAE J1127_202508, Low Voltage Battery Cable, https://www.sae.org/standards/j1127_202508-low-voltage-battery-cable | Primary (catalogue scope) |
| 20 | Lectromec, SAE J1127 and J1128 specifications, https://lectromec.com/sae-j1127-j1128-battery-cable-and-primary-wire-specifications/ | Secondary |
| 21 | GM Upfitter Integration, Electrical Manual, 2010 Light Duty Full Size C/K Trucks, https://www.gmupfitter.com/wp-content/uploads/2021/05/2010_LD_FS_PU_Elec_1_7_D1_100813.pdf | Primary (OEM) |
| 22 | GM Upfitter Integration, Electrical Manual, 2014 Light Duty Full Size C/K Trucks, https://www.gmupfitter.com/wp-content/uploads/2021/05/2014-BBM-Electrical-section_10_18_2013_WIP.pdf | Primary (OEM) |
| 23 | Chrysler wire colour codes, FWD cars, https://www.stanwatkins.com/eva/wrcode.htm | Secondary |
| 24 | BS AU 7a:1983, Specification for colour code for road vehicle electrical cables, reseller catalogue, https://www.en-standard.eu/bs-au-7a-1983-specification-for-colour-code-for-road-vehicle-electrical-cables/ | Secondary (catalogue; BSI page not fetched) |
| 25 | mgb-stuff.org.uk, BS-AU7 colour codes, https://www.mgb-stuff.org.uk/colourcodes.htm | Secondary |
| 26 | Jaguar Clubs of North America, Lucas wiring colours, https://www.jcna.com/lucas-wiring-colors-0 | Secondary |
| 27 | ISO 6722-1:2011 preview (scope, 4.8, Annex C), https://cdn.standards.iteh.ai/samples/50022/025962355eb24d95b13c98566c51f17e/ISO-6722-1-2011.pdf | Primary (standard text, preview) |
| 28 | ISO 19642-1:2023 preview (foreword, introduction, 3.3.11, Table 3), https://cdn.standards.iteh.ai/samples/81326/f53ea1c5a5f340f993e7ae87bbf2651f/ISO-19642-1-2023.pdf | Primary (standard text, preview) |
| 29 | ISO 11898-2:2024 preview (scope), https://cdn.standards.iteh.ai/samples/85120/1e8cd4d7185d4fc9969cf8bcd4de5efc/ISO-11898-2-2024.pdf | Primary (standard text, preview) |
| 30 | ISO 6469-3:2011 preview (3.30, 3.31, 6.2), https://cdn.standards.iteh.ai/samples/45479/4dd589196f204a21a2ae18c1638e8197/ISO-6469-3-2011.pdf | Primary (standard text, preview) |
| 31 | ISO 6469-3:2021 catalogue, https://www.iso.org/standard/81746.html | Primary (catalogue, via search summary) |
| 32 | UNECE Regulation No 100, 01 series, Official Journal L 57, 2 March 2011, https://eur-lex.europa.eu/LexUriServ/LexUriServ.do?uri=OJ:L:2011:057:0054:0085:EN:PDF | Primary |
| 33 | 49 CFR 571.305 (FMVSS 305), Cornell LII text, https://www.law.cornell.edu/cfr/text/49/571.305 | Primary (regulation text) |
| 34 | SAE J1673_201203, High Voltage Automotive Wiring Assembly Design, https://www.sae.org/standards/j1673_201203-high-voltage-automotive-wiring-assembly-design/ | Primary (catalogue, page did not render) |
| 35 | Lectromec, Aerospace high voltage systems and the automotive standard (quotes J1673 3.5.3), https://lectromec.com/blog/hv_automotive_standard/ | Secondary |
| 36 | SAE J1962 APR2002 full text, https://archive.org/stream/gov.law.sae.j1962.2002/sae.j1962.2002_djvu.txt | Primary (standard text) |
| 37 | Incartec, Typical OE CANbus wire colours, https://incartec.blob.core.windows.net/instructions/CANbus%20colour%20chart.pdf | Secondary (aftermarket installer chart) |
| 38 | Autosport Labs wiki, BMW E46 CAN, https://wiki.autosportlabs.com/BMW_E46_CAN | Secondary |
| 39 | ISO 21780:2020, Road vehicles, Supply voltage of 48 V, https://www.iso.org/standard/71607.html | Primary (catalogue) |
| 40 | Existing harness files in this folder: `README.md`, `BM_Shifter_WireList_RevA.csv`, the five `*_ICD_RevA.csv` | Project |

## 1. Germany: DIN 72552 terminals, DIN 72551-7 colours, OEM assignments

**What DIN 72552 is.** The DIN Media scope for part 2 says it "specifies codes of terminal markings" so that "vehicle manufacturers and suppliers of electrical systems [can] specify an identical interface definition for electrical terminals" [1]. The familiar numbers are 30 (battery positive, direct), 31 (return to battery negative or ground), 15 (battery positive through the ignition switch), 50 (starter control), 56 (headlamps), 58 (parking and instrument lighting), 85/86 (relay coil) and 87 (relay contact) [3]. Neither the catalogue scope nor the Wikipedia summary mentions colour [1][3]. Confirmed: DIN 72552 designates terminals, not wire colours.

**Where the German colour standard actually lives.** DIN 72551-7:2014-12, "Road vehicles, Low-tension cables, Part 7: Colours and colour marking of low-tension cables", is a separate 7-page standard that replaced the 1996 edition [2]. Search summaries of its scope say it "specifies the colours and design of colour marking" and proposes "preferred colour combinations ... to minimize error rates in cable assembly", referencing IEC 60304 (standard insulation colours) and IEC 60757 (colour letter codes) [2]. **?** I could not read the body. Whether it assigns colours to circuits or terminals, or only defines the available colours and stripe geometry, needs the standard itself (about 60 EUR from DIN Media). My reading of the catalogue text is the latter.

**The OEM and Bosch-era convention.** A German enthusiast reproduction of the "nach DIN 72551" table gives the classic assignments: red (rt) for terminal 30 feeds (starter to alternator, ignition and light switches, unfused consumers), black (sw) for battery to starter and ignition circuits, brown (br) for ground, white (ws) for main beam, yellow (ge) for dipped beam, grey (gr) for tail and marker lights, green (gn) for ignition coil to breaker, and light blue (hb) for warning lamps [7]. The same page states the two-colour rule: "Die erste Farbe (Grundfarbe) dient zur Feststellung des Verwendungszwecks, die zweite Farbe (Kennfarbe) dient zur Identifizierung der speziellen Leitung" (the base colour states the purpose, the stripe identifies the particular wire) [7]. Ground = brown is the consistent German answer [7][9].

**Diagram abbreviations.** VW: ws white, sw black, ro red, br brown, gn green, bl blue, gr grey, li purple, ge yellow, or orange, rs pink, written base/stripe with a slash, e.g. `ws/ge`, and in use since at least 1975 [6]. T3-Pedia notes these do not follow IEC 60757 [6]. Mercedes WIS uses the same words but `rt` for red and adds `vi` violet, `nf`/`tr` transparent [8]. BMW schematics use RT, SW, WS, BL, GN, GE, GR, BR, VI, and write the body colour first ("GRSW or GR/SW or GR-SW"), with BR "always ground" and RT battery direct [9] (motorcycle-oriented site, but the same code family; **?** a BMW car WDS legend would confirm). Note `ro` (VW) versus `rt` (Mercedes, BMW) for red, and that VW's `bl` means blue.

## 2. Japan: JIS C 3406, JASO D607/D611, and the Toyota, Nissan, Honda letters

**JIS D 0616 is not a wire standard.** The only catalogue hit for that number is "System of cone fits" (1996) **?**. The Japanese colour rules I could confirm are in JIS C 3406 and the JASO harness standards. A JSA catalogue check with the exact number would settle it.

**JIS C 3406:1993, Low-voltage cables for automobiles.** Current, last confirmed 2023-10-20 [11]. Clause 1 covers vinyl-insulated low-voltage cables for automobiles (the AV family, with AVS, AVSS and AEX referenced in the tables) [10]. Clause 5, Table 2 assigns letter symbols to eight base colours: black B, white W, red R, green G, yellow Y, brown Br, blue L, light green Lg, with colour references to JIS Z 8721 [10]. The two-colour rule is stated in the text: where a colour identification has two colours, "the first colour is the base colour of the wire and the second is the marking colour; example, BW means base B with marking W" [10]. Table 3 gives a priority order of combinations [10]. So the base-then-stripe order and the `L` = blue trap are in the standard itself.

**JASO D607 and D611.** JASO D607-1999 "Colour code for wiring harness" is the harness-level assignment (which colour for charging, starting, lighting, signal circuits). The scribd copy shows only the revision note: purple added, dark green and charcoal brown removed, green unified for signal lamps, orange added as a marking colour [12]. **?** The actual circuit table needs the JSAE document. JASO D611 is the cable construction standard for AVS, AVSS, CAVUS and similar, rated 30 V AC / 60 V DC, excluding the AV types in JIS C 3406 [13].

**Toyota.** Toyota's own translation table (AIM 005 404-1, 2023) lists L blue, B black, BR brown, DL dark blue, DG dark green, G green, GR grey, LB light blue, LG light green, NO natural, O orange, P pink, R red, PU purple, SB sky blue, W white, Y yellow, V violet, LA lavender [14]. The 1978 FJ40 diagram carries the rule in Toyota's words: "Wiring colour code is shown with alphabetical letter/s. The first letter indicates the basic colour for the wire, and the second letter indicates the spiral line colour ... Example: RG is for Red and a Green line" [15]. Modern EWDs hyphenate: the 2004 Prius CAN page shows CANH as W, CANL as B on shielded pairs, and grounds as W-B [16]. Ground = W-B (white with black stripe) or B is confirmed on that page [16].

**Nissan.** The service manual legend: B black, W white, R red, G green, L blue, Y yellow, LG light green, BG beige, BR brown, LA lavender, OR or O orange, P pink, PU or V purple, GY or GR grey, SB sky blue, CH dark brown, DG dark green; "When the wire colour is striped, the base colour is given first, followed by the stripe colour ... L/W = Blue with White Stripe" [17]. Same letters as Toyota, slash instead of hyphen.

**Honda.** Honda diagrams use three-letter English abbreviations (BLK, WHT, RED, GRN, BLU, YEL, ORN, PNK, BRN, GRY, PUR, LT GRN, LT BLU) with BLK for chassis ground **?** (forum and installer sources only; a Honda ETM legend page would confirm).

## 3. USA: SAE J1128 and J1127 qualify cable, colour is OEM house style

SAE J1128 "covers low voltage primary cable intended for use at a nominal system voltage of 60 VDC (25 VAC) or less in surface vehicle electrical systems" and lists the types TWP, GPT, HDT, STS, HTS, TXL, GXL, SXL, TWE, GTE and THE; current revision August 2025 [18]. SAE J1127 is the matching battery cable standard with the same 60 V scope [19]. Neither catalogue scope mentions colour, and a wire-industry summary of both standards likewise says nothing about colour beyond the insulation classes [20]. Manufacturer J1128 sheets simply offer the wire "in standard colours" (black, brown, red, orange, yellow, green, blue, violet, grey, white, pink). Confirmed as far as the public scope goes: SAE specifies construction and tests, not a colour code. **?** Whether J1128 has an informative colour clause inside the body needs the standard.

There is no US national colour code for vehicle wiring; each OEM keeps its own, and they changed over time:

- **GM**, 2010 body builder manual: three-letter and D-/L- style codes such as TN, TN/BK, D-GN/WH, D-BU, YE, PU, BK [21]. By the 2014 manual GM had moved to ISO/IEC-style two-letter codes: RD/VT, BN, GY, D-BU, WH, BN/YE, L-GN, VT, PU/L-GN [22]. Older service manuals use BLK, WHT, RED, GRN, BLU, YEL, ORN, PPL, TAN, PNK, DK GRN, LT BLU, GRY, BRN **?** (forum reproductions of GM legends; the ST-350-88 light truck wiring manual would confirm).
- **Chrysler**: BK black, BR brown, DB dark blue, DG dark green, GY grey, LB light blue, LG light green, OR orange, PK pink, RD red, TN tan, VT violet, WT white, YL yellow, tracer written after a slash or an asterisk for the default white or black tracer [23]. **?** The rambodybuilder 8W-01 section (Chrysler primary) refused connection twice; it is the confirming document.
- **Ford**: two-letter BK, BN, BU, GN, GY, LB, LG, OG, PK, RD, VT, WH, YE with a hyphen or slash for the tracer **?** (forum and scribd reproductions; a Ford wiring diagram "symbols" page would confirm).

Ground = black is the consistent US answer [21][23]. Base colour first, stripe second, in all three houses [21][23].

## 4. UK: BS AU 7 and the Lucas code

BS AU 7a:1983, "Specification for colour code for road vehicle electrical cables", released 1983-12-30, "specifies requirements for a colour code for electrical cables used in road vehicles that identifies each circuit by the colour of the cables used", and the catalogue notes a 1968 edition [24]. The original BS AU 7 dates from 1963 and codified the existing Lucas convention. The code itself (from two consistent enthusiast reproductions of the Lucas table) [25][26]:

| Letter | Colour | Circuit |
| --- | --- | --- |
| N | Brown | Main battery feed, unfused |
| P | Purple | Battery-fed accessories, fused (horn, interior light) |
| W | White | Ignition-switched, unfused (ignition circuits) |
| G | Green | Ignition-switched, fused (wipers, flashers) |
| R | Red | Side, tail and instrument lighting |
| U | Blue | Headlamps |
| B | Black | Earth |
| S, LG, O, Y, K | Slate, light green, orange, yellow, pink | Secondary colours |

Tracers: the code is two letters, base then trace, "WG = White with green tracer, RLG = Red with a Light Green tracer"; blue/white is main beam, blue/red dipped beam, white/red starter solenoid, green/purple stop lamps, and so on [25][26]. Note U for blue and N for brown, because B and P were taken. **?** The BSI catalogue page itself was not fetched; the reseller page carries the same title and date.

## 5. ISO: cable standards and CAN do not set colours

- **ISO 6722-1:2011** "specifies the dimensions, test methods, and requirements for single-core 60 V cables ... (60 V d.c. or 25 V a.c.)" and additional requirements for 600 V cables, and applies to cores in multi-core cables [27]. Clause 4.8 "Recommended colours" points to an informative Annex C, and the annex tables are "informative, they are not required; however, they may be applied by agreement between customer and supplier" [27]. Withdrawn in favour of ISO 19642.
- **ISO 19642-1:2023** scope: "defines terms in the field of cables applied in road vehicle general purpose applications, for use in the other parts of the ISO 19642 series" [28]. Its introduction says the series was created "to improve the general structure of the ISO automotive electric cable standards", that "many other standards currently refer to ISO 6722-1, ISO 6722-2 and ISO 14572 ... [which] will be replaced later by the ISO 19642 series", and "for new automotive cable projects, customers and suppliers are advised to use the ISO 19642 series" [28]. Definition 3.3.11 "colour code" is followed by Table 3, recommended colours and codes: black BK, blue BU, brown BN, green GN, orange OG, red RD, violet VT, white WH, yellow YE, with the note "Other colours can be used based on agreement between customer and supplier (see IEC 60757)" [28]. Annex B gives colour concentrations [28]. So ISO gives you a palette and a letter code, never a circuit assignment.
- **ISO 11898-2:2024** "specifies physical medium attachment (PMA) sublayers for the controller area network (CAN)" and explicitly says "the physical medium dependent (PMD) sublayer is not in the scope of this document" [29]. The word colour does not appear in the preview [29]. CAN wire colour is entirely OEM choice.

## 6. Near-universal conventions and the one that is law

**Red = battery positive.** Every house table above uses red for a positive feed (DIN convention terminal 30 [7], US OEMs [21][23]), except Lucas, where brown is the unfused battery feed and red is lighting [25]. Treat "red = 12 V" as safe everywhere but a classic British car.

**Ground.** Brown in German practice [7][9]; black in US [21][23], UK [25] and Japanese practice (Toyota W-B or B [16]). A brown wire therefore means opposite things on a VW and on a Land Rover.

**Orange = high voltage, and this one is mandated.** Three independent texts:

- UNECE R100, 01 series, para 5.1.1.5.3: "Cables for high voltage buses which are not located within enclosures shall be identified by having an outer covering with the colour orange" [32].
- FMVSS 305, 49 CFR 571.305 S5.4.1.2: "Cables for high voltage sources which are not located within electrical protection barriers shall be identified by having an outer covering with the colour orange"; applies above 60 VDC or 30 VAC (S3, S4) [33].
- ISO 6469-3:2011 clause 6.2, Marking of voltage class B wiring: "The outer covering of cables and harness for voltage class B electric circuits not within enclosures or behind barriers shall be marked with orange colour", with voltage class A below 30 V AC rms or 60 V DC and class B from there to 1000 V AC or 1500 V DC (3.30, 3.31) [30]. The 2021 edition splits class B into B1 and B2, keeps orange for B2 and allows orange-and-purple for B1 **?** (search summary of [31]; the 2021 text would confirm).
- SAE J1673 (stabilized 2012) is a recommended practice for 50 V to 600 V harnesses and, per a secondary quote of its section 3.5.3, wants "a permanent orange harness covering material" or orange primary insulation on separately routed cable [34][35]. **?** The SAE page did not render.

**Blue for 48 V.** Light blue connectors and cable for 48 V mild-hybrid systems is widely reported as industry practice borrowed from forklift battery colour codes, but ISO 21780 (48 V electrical requirements and tests) is a test standard [39] and I found no standard that mandates blue **?**. Treat it as convention. It matters here only as a warning: do not use blue as a "power" colour on an EV, and do not use orange for anything under 60 V (see section 9).

## 7. CAN bus pair colours by OEM

| OEM | CAN High | CAN Low | Status |
| --- | --- | --- | --- |
| VW group, drivetrain CAN | orange/black | orange/brown | Confirmed, SSP 269: "The CAN wires ... are coloured orange. The CAN high wire in the drivetrain CAN data bus has an additional black marking. On the convenience CAN data bus, the additional colour is green and on the infotainment CAN data bus, it is violet. The CAN low wire is always marked brown" [4]; same list in the Golf workshop manual [5] |
| VW group, convenience CAN | orange/green | orange/brown | Confirmed [4][5] |
| VW group, infotainment CAN | orange/violet | orange/brown | Confirmed [4][5] |
| GM high-speed GMLAN, 2010 | TN/BK, circuit 2500 (+) | TN, circuit 2501 (-) | Confirmed, OEM upfitter manual [21] |
| GM high-speed GMLAN, 2014 | D-BU 2500 / GY 3890 / BN/YE 6105 (bus +, several buses) | WH 2501 / WH 3891 / BN 6106 | Confirmed, but tan is gone and colours vary by bus and connector [22] |
| Toyota, 2004 Prius CAN | W | B | Confirmed on the EWD page [16]; Toyota manuals say junction connectors are told apart "by the colours of the bus lines", so it varies by model **?** |
| BMW PT-CAN | yellow/red | yellow/brown | Widely reported (forums, [38]) **?**; a WDS extract would confirm |
| BMW K-CAN, 1 and 3 series | green/orange | green | Aftermarket chart [37] **?** |
| Mercedes | pink/black | pink/white | Aftermarket chart [37] **?** |
| Ford | white/orange | white | Aftermarket chart [37] **?** |

SSP 269 also explains why a scope trace and a diagram disagree: "For reasons of clarity, the CAN wires are shown in this SSP as completely yellow or completely green in line with the VAS 5051 display. The CAN high wire is always yellow, the CAN low wire is always green" [4]. That yellow-high, green-low pairing is the origin of the common aftermarket colour choice, not a standard.

**OBD-II.** SAE J1962 (April 2002) Table 1 puts CAN_H on pin 6 and CAN_L on pin 14, chassis ground on 4, signal ground on 5, permanent positive on 16, and "contains no wire colour requirements" [36]. The tan and tan/black on GM pins 6 and 14 [21] are GM's choice, not J1962's.

## 8. How stripe colours are written, and the traps

Every house writes the base colour first and the stripe second: Germany with a slash (`bl/ws`, blue with white stripe) [6][7], BMW also concatenated or hyphenated (`GRSW`, `GR-SW`) [9], Japan with a hyphen (Toyota `W-B`, `L-Y`) [15][16] or a slash (Nissan `L/W`) [17], or concatenated in the cable standard itself (JIS `BW`) [10], the US with a slash (`TN/BK`, `D-GN/WH`, `LG/BK`) [21][23] or a space (`DK GRN/WHT`) **?**, the UK concatenated (`WG`, `RLG`) [25]. The rule is universal; only the separator and the letters differ.

The traps, all real:

- German `bl` is blue [6]; Japanese `B` is black and `L` is blue [10][14]; British `B` is black and `U` is blue [25]. `BL` on a Chrysler diagram is blue [23].
- German `br` is brown and means ground [7][9]; British `N` is brown and means live battery [25].
- German `ro` (VW) and `rt` (Mercedes, BMW) are both red [6][8][9]; `R` is red in Japan and the UK [14][25]; `RD` is red in ISO 19642-1 Table 3 [28].
- `ws` white versus `sw` black on German diagrams is the classic misread [9].
- `P` is pink in Toyota and Nissan [14][17], purple in Lucas [25], and `PU`/`PPL` is purple in Nissan and GM [17][21].
- `GR` is grey in Japan [14][17] and green in some three-letter US legends; `GY` is grey in GM 2014, Chrysler and ISO [22][23][28].

The only letter set backed by an international standard is ISO 19642-1 Table 3, which is the IEC 60757 set: BK, BN, RD, OG, YE, GN, BU, VT, GY, WH (plus PK for pink in IEC 60757) [28]. GM's 2014 manual already uses it [22].

## 9. What the Black Moon shifter harness should adopt

The Rev A wire list already carries a "Colour (proposed)" column [40]. This section checks those 28 proposals against the findings and proposes the in-house rule they should follow. Nothing here edits the CSV; it is input to the design review.

**Choose one convention and write it down.** The harness meets three worlds: an AEM VCU275 (US house style, black ground), a Waveshare ESP32 board (no convention), and a car being built as an EV, where orange is legally reserved. No published code fits all three, so the right answer is a small in-house table modelled on the US and ISO pattern (red positive, black ground, base/stripe order) with the ISO 19642-1 two-letter codes as the short form, because they are the only letter set a standard defines [28] and they avoid every trap in section 8.

**Rules, with the reason for each:**

1. **Red base = 12 V.** Solid red for the unfused main-relay feed `MRIGN_12V` (W17), red/white for the fused `NODE_12V_F` (W18 to W21). The stripe means "downstream of the fuse", which is the DIN "Kennfarbe identifies the particular wire" idea [7] applied to the one distinction that matters when tracing a short. Already what the list says [40].
2. **Black base = ground and returns, stripe = which return.** Solid black for chassis `GND_PWR` (W22), `LED_RTN` (W10) and the board-local `CAN_GND` (W12); black/white for `BTN_RTN` (W05); black/pink for `VCU_SENSOR_GND` (W27). The phantom-press rule needs `BTN_RTN` and `LED_RTN` to be visibly different wires all the way to the faceplate [40], and a stripe does that. Black/pink for the VCU sensor ground says "this black is not chassis ground, it is the VCU's analog reference" and pairs with the pink 5 V line. US, UK and Japanese practice all read solid black as ground [16][21][25], and the VCU side is US. Already what the list says [40].
3. **White base = 3.3 V logic family.** Buttons `BTN_P/R/N/D` (W01 to W04) are white with a red, yellow, blue or green stripe, the stripe being the gear's LED colour. Keep that, it is a good mnemonic. Add: solid white = the 3.3 V rail itself, so change `CAN_3V3` (W11) from orange to white. Reason: orange is the HV colour on this car [30][32][33] and a technician who sees an orange wire on a HAT should be looking for 400 V, not 3.3 V. A white family also keeps 3.3 V clearly apart from red 12 V and pink 5 V.
4. **Solid LED colour = LED anode line.** `LED_P` red, `LED_R` yellow, `LED_N` blue, `LED_D` green (W06 to W09), matching the lamp each one drives. Red is also the 12 V colour, but W06 is 22 AWG (0.33 mm²) in a 12-way connector that carries no 12 V, and the legend says so; if the reviewer wants zero overlap, make W06 red/black. Already what the list says [40].
5. **Brown base = relay outputs to the VCU, stripe = gear.** `VCU_PRKSW` brown/red, `VCU_REVSW` brown/yellow, `VCU_NTRLSW` brown/blue, `VCU_DRVSW` brown/green (W28, W23, W26, W24), stripes again matching the gear colours. Trap to record in the legend: brown is ground in German practice [7][9], so the legend must say "brown is a signal family here, never ground". If the reviewer would rather not fight that reflex, grey base with the same stripes is the fallback (grey is unassigned everywhere in sections 1 to 4 except Lucas slate). Rev B, if the calibration lead moves all four to 12 V digital inputs, keeps the same four colours; only the far-end pins change.
6. **Pink = VCU 5 V sensor supply** (W25). Neither 12 V nor 3.3 V, and pairs with black/pink. Already what the list says [40].
7. **CAN3 pair: follow the VCU side, else solid yellow high, solid green low.** The current proposal is yellow/green for `CAN3_H` and green/yellow for `CAN3_L` (W15, W16) [40]. Two wires carrying the same two colours in mirror image are hard to tell apart once twisted, and that is the pair a scope probe goes on. First choice: match whatever the existing CAN3 wires between the VCU and the CCU already are, because the stub lands beside them; check at the connector before ordering wire. If there is nothing to match, use solid yellow for H and solid green for L, which is the VAS 5051 display convention VW documents [4] and the common aftermarket pairing. Yellow and green also appear on W07 and W09, but those live in the console 12-way and never share a connector with the CAN stub. Do not use VW's orange/black and orange/brown: orange is HV here.
8. **Board-local logic:** `CAN_TX` grey, `CAN_RX` violet (W13, W14). Both unassigned elsewhere, both short, fine.

**Proposed colour table for the harness:**

| Family | Base | Stripe rule | Wires |
| --- | --- | --- | --- |
| 12 V unfused | RD | none | W17 |
| 12 V fused | RD | WH = after the fuse | W18, W19, W20, W21 |
| Ground and returns | BK | none = chassis or LED or CAN return; WH = button return; PK = VCU sensor ground | W22, W10, W12; W05; W27 |
| 3.3 V rail | WH | none | W11 (change from orange) |
| 3.3 V logic inputs | WH | RD P, YE R, BU N, GN D | W01, W02, W03, W04 |
| LED anodes | LED colour | none | W06 RD, W07 YE, W08 BU, W09 GN |
| VCU 5 V sensor supply | PK | none | W25 |
| Relay outputs to VCU | BN (or GY, review) | RD P, YE R, BU N, GN D | W28, W23, W26, W24 |
| CAN3 pair | YE high, GN low (or match the car) | none | W15, W16 (change from YE/GN mirror pair) |
| CAN logic | GY tx, VT rx | none | W13, W14 |
| Reserved, never used below 60 V | OG | | none |

**How to document it.** Keep the "Colour (proposed)" column in `BM_Shifter_WireList_RevA.csv` as the source of truth, spelled out in full ("White / Red") so it reads without a key, and add a second short-code column ("WH/RD") in the ISO 19642-1 letters for the RapidHarness label and for anyone who prints the schedule small. Write base/stripe with a slash, base first, matching the US and German habit and the way the CSV already reads. Put the legend table above into `README.md` under "Net names" at the next revision, with the three sentences that carry the safety content: red is 12 V, orange is reserved for HV and does not appear in this harness, brown is a signal family and not ground. Then check step 5 of the RapidHarness procedure (export and diff) also diffs the colour column, so a wrong reel shows up before it is cut.
