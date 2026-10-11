# Aozora Embedded UI Research

Research into in-vehicle and embedded display software (Qt, QML and the alternatives) and
where it fits in Aozora's work.

> Status: **draft**, compiled October 11, 2026. Tesla details are circumstantial (see Section 3);
> confirm licensing terms with The Qt Company before shipping anything to a client.

---

## 1. Why This Matters to Aozora

Aozora's boards and harnesses already put vehicle data on the CAN bus. A screen that shows that
data is the natural next layer:

- **EV conversions** need a dash or status display once the donor car's cluster no longer knows
  what the drivetrain is doing (state of charge, pack temperature, faults, charge status).
- **Custom PCBs** such as CAN gateways and interface boards can drive a small display directly.
- **Test tools** such as [Product 01](Product-List.md#01-digital-circuit-tester-with-magnetic-grounding-lug)
  need a readout.

**Conclusion:** learn **Qt 6 with Qt Quick (QML)**. It is C++, runs on the same Linux and
microcontroller boards Aozora would bring up anyway, and covers both large Linux screens and
small bare-metal displays. EE-plus-Qt is a rare combination across automotive, medical devices,
test equipment, industrial controls and consumer hardware.

---

## 2. What the EV Makers Use

Both Tesla and Rivian are overwhelmingly C and C++ for software that runs in the vehicle.

| Layer | Language / Tool | Notes |
|-------|-----------------|-------|
| Microcontrollers (battery, motor, body controllers) | C / C++ | Often restricted, C-like C++ (no exceptions, no dynamic allocation) for real-time and safety certification |
| Main vehicle computers (gateway, driver assist) | C++ on custom Linux | Autopilot runtime is C++; neural networks trained in Python / PyTorch |
| Tesla infotainment | Qt / QML + C++ | QML for controls and animation; C++ for vehicle data and performance-critical rendering; custom 3D (likely OpenGL / Vulkan) |
| Rivian infotainment | Android Automotive OS + Unreal Engine | Android base OS; Unreal for the visible UI and 3D scenes |
| Phone apps | Swift (iOS), Kotlin (Android) | Talk to cloud services; never run in the car |
| Tooling, test, data, ML | Python | Both companies |
| Cloud / backend | Go and similar | OTA updates, telemetry, app backend |

Rust is appearing in new vehicle services, especially at Rivian. Both companies hire mostly C++
engineers and expect the UI toolkit to be learned on the job.

---

## 3. Who Uses Qt

### 3.1 Tesla (circumstantial)

Not officially announced, but:

- The Qt Company has listed Tesla as a customer in automotive materials since the original Model S.
- Tesla's in-car open-source license disclosures have included Qt.
- Tesla UI job postings have asked for Qt / QML experience for years.

Uncertain: how much of the current UI is QML versus custom C++ rendering. Tesla has rebuilt its
interface more than once.

### 3.2 Rivian (no Qt)

- **Android Automotive OS** base, confirmed by Google and Rivian (May 2024), in use since the first
  R1. Rivian builds its own apps; no Android Auto or CarPlay.
- **Unreal Engine** for the display UI, expanded from the driver display to the full infotainment
  center with the second-generation R1.
- **RivianOS 2** (September 5, 2026) unified R1 and R2 on one stack. Gen 2 R1 and R2 run Unreal
  Engine 5; Gen 1 R1 stays on Unreal Engine 4 due to hardware limits.

### 3.3 Confirmed Qt users

| Company | Use |
|---------|-----|
| Mercedes-Benz | Foundation of the MBUX UI (2018); expanded in late 2023 to Qt 6 for MB.OS across all displays |
| General Motors | Qt has said it widened tool access for GM |
| Suzuki | e Vitara digital cockpit |
| LG Electronics | webOS-based in-vehicle content platform (major Tier 1 infotainment supplier) |

Qt's CEO has claimed most automotive players already have Qt-based assets.

---

## 4. Alternatives for In-Car UI

| Option | Who | Notes |
|--------|-----|-------|
| Android Automotive OS | GM, Volvo / Polestar, Honda, Ford, Rivian; VW Group from 2026 (Cupra) | Full in-car OS, UI in Kotlin. ABI Research projected ~90% of mid-to-high models shipping it in 2026, under 6% with Google Automotive Services |
| Unreal Engine / Unity | Rivian, GM (Hummer EV, Lyriq), Mercedes MBUX Hyperscreen (Unity) | Game engines for 3D-heavy UI |
| Kanzi (Rightware) | BMW, Audi | Dedicated automotive 3D HMI tool |
| EB GUIDE, Crank Storyboard, Altia | Various | Older specialised HMI tools for clusters and safety-rated displays |
| Flutter | Toyota | Used in-car |
| Web stacks (Chromium) | Some OEMs and suppliers | |

Android Automotive does not prevent CarPlay; Volvo, Polestar, Honda and Ford ship both. GM, Tesla
and Rivian omit CarPlay by business choice.

**Why not Android for Aozora:** it means a second ecosystem (Kotlin, Android build system) that
does not connect back to the hardware Aozora designs, and it does not run on microcontrollers.

---

## 5. Qt in Brief

- **Qt** is the whole framework: a C++ library plus tools (Qt Creator IDE, build system,
  cross-compilers) covering UI, networking, files, threads, databases, serial, Bluetooth and more.
  It is what you install and what a company licenses.
- **QML** is the UI language inside Qt, in the **Qt Quick** module.
- Two UI approaches:
  - **Qt Widgets:** older, pure C++, classic desktop look, stiff for animation and touch. Use only
    for desktop tools.
  - **Qt Quick / QML:** declarative, GPU-rendered, built for touch and fluid animation. What car
    dashboards and embedded devices use.
- **Typical split:** C++ reads the CAN bus, sensors and data and exposes values as properties;
  QML describes the screens and reacts when those values change.

```qml
Rectangle {
    width: 200; height: 60
    color: pressed ? "#3a7bd5" : "#2c2c2c"
    Behavior on color { ColorAnimation { duration: 150 } }
    Text { anchors.centerIn: parent; text: "Lock"; color: "white" }
}
```

**Is it modern?** Qt dates to the mid-1990s, but Qt 6 is current: declarative GPU-rendered UI (the
same model as SwiftUI, Jetpack Compose and React), rendering through Vulkan, Metal and Direct3D,
Qt Quick 3D, C++17 minimum, yearly releases with LTS versions (6.8 is the current LTS), Figma
import in Design Studio, and Qt for MCUs for bare-metal targets. Ignore tutorials for Qt 4 or
early Qt 5.

---

## 6. Hardware Targets

| Path | Runs on | Good for | Starter board |
|------|---------|----------|---------------|
| **Linux** | Raspberry Pi 4 or similar SoC with a touchscreen | Large infotainment-style screens, conversion dashboards | Raspberry Pi 4 + touchscreen |
| **MCU** (Qt for MCUs) | Microcontroller, no OS: instant boot, low power, cheap | Thermostats, appliance panels, e-bike dashes, industrial panels, small secondary car displays (climate strips, small clusters) | STM32F769I or STM32H750B Discovery (under $100) |

Qt for MCUs evaluation kits listed in the installer: Infineon TRAVEO T2G Cluster 4M Lite, Infineon
PSOC Edge E84, NXP i.MX RT1050 / RT1060 / RT1064 / RT1170 EVKs, Renesas EK-RA8D1, STM32F769I
Discovery, STM32H750B Discovery.

- **NXP i.MX RT1064 EVK:** 600 MHz Cortex-M7 "crossover" MCU with built-in flash; display,
  Ethernet, USB and camera connectors; usually paired with NXP's LCD panel. Roughly $100–150.

Both paths are real automotive use cases. For Aozora, the MCU path pairs naturally with a custom
PCB; the Linux path suits a full conversion dashboard.

---

## 7. Licensing

| Option | What it is | Commercial use |
|--------|------------|----------------|
| Qt Community Edition | Open-source framework (GPL / LGPL) | Yes, if the license obligations are met |
| Qt Edu for Developers | Commercial Device Creation Platform, free for 12 months with a school email; Raspberry Pi 4 and selected MCU targets | **No.** Non-commercial only |
| Qt Design Studio Community Edition | Free visual tool for QML layouts | Skip until QML is learned by hand |
| Qt Edu for Designers | Enterprise Design Studio, free for students | Skip for now |

**Guardrail:** anything built under an Edu license is non-commercial. Client work and products
must be built under open-source terms (meeting LGPL / GPL obligations) or a paid commercial
license. _Open: confirm which modules Aozora would need (Qt for MCUs, Boot to Qt, etc.) are
available outside a commercial license, and price a commercial seat._

---

## 8. Learning Path

1. Install Qt 6 (desktop package only) and build something small in QML on a laptop. Start with
   the Qt Learning Hub **Develop** track (C++, QML, signals and slots); Design and Test tracks later.
2. Sign up for Qt Edu for Developers with a school email when ready for hardware.
3. Cross-compile onto a Raspberry Pi 4 with a touchscreen, or pick up an STM32 Discovery board for
   the MCU path. Add those targets through the Maintenance Tool when the hardware arrives.
4. **First Aozora-relevant build:** a QML dash that reads live CAN data (SOC, pack temperature,
   faults) from a conversion like the 997.

**Installer selections (Qt 6.12):** desktop development only. Skip mobile (Android / iOS, several
GB unused), embedded and MCU packages until the board is on hand, and Design Studio.

**Certifications:** three exams at €100 each (about $115): Qt Foundation (Qt 6.8 LTS), Qt 5 and QML
Essentials, Qt 5 and Quick UI Developer. They assume experience and teach nothing. Hold off; a
project running on real hardware is a stronger credential.

---

## 9. Open Questions

- Offer display / HMI work as a service, or only build it into Aozora's own boards and kits?
- Linux or MCU first? (Depends on whether the first display product is a conversion dash or a
  small panel on a custom PCB.)
- Commercial Qt license cost versus LGPL compliance effort for client deliverables?

---

## 10. Sources

- [Rivian's software is based on Android Automotive (9to5Google)](https://9to5google.com/2024/05/17/rivians-software-is-based-on-android-automotive-google-says/)
- [Rivian display UI powered by Unreal Engine (Epic Games)](https://www.unrealengine.com/spotlights/rivian-brings-adventurous-spirit-to-new-display-ui-powered-by-unreal-engine)
- [Rivian unifies its lineup on one software platform (Automotive World)](https://www.automotiveworld.com/news/rivian-unifies-its-vehicle-lineup-on-one-software-platform/)
- [Qt selected for IVI systems by leading OEMs (Qt)](https://www.qt.io/press/qt-selected-for-in-vehicle-infotainment-ivi-systems-by-leading-automotive-oems)
- [Mercedes-Benz builds next-generation OS with Qt (Automotive Interiors World)](https://www.automotiveinteriorsworld.com/news/connectivity/mercedes-benz-builds-next-generation-operating-system-with-qt.html)
- [Mercedes-Benz using Qt to build new OS (SD Times)](https://sdtimes.com/softwaredev/mercedes-benz-is-using-qt-framework-to-build-new-operating-system-for-its-cars/)
- [Qt features in LG's automotive content platform (Qt)](https://qt.io/press/qt-features-lgs-advanced-automotive-content-platform)
