# Hardware

Two-layer PCB with the TI LDC1612 inductance-to-digital converter, LC tank capacitors for both belts and PicoBlade connectors. A Seeed Studio XIAO nRF52840 is soldered onto the board via its castellated pads. Designed in KiCad 10.

<p align="center">
  <img src="../docs/images/pcb_assembled.jpeg" alt="Assembled PCB with the XIAO nRF52840 and the LiPo battery" width="400">
</p>

## Files

| | |
|---|---|
| `RIP_Belt_LDC1612.kicad_pro` / `.kicad_sch` / `.kicad_pcb` | KiCad project |
| `RIP_Belt_LDC1612.pdf` | Schematic as PDF |
| `Custom_libraries/` | XIAO nRF52840 symbol and footprint (linked via `sym-lib-table` / `fp-lib-table`) |
| `production/` | Gerbers, BOM and CPL for JLCPCB |
| `fabrication-toolkit-options.json` | Fabrication Toolkit plugin settings |

## Circuit



<p align="center">
  <img src="../docs/images/schematic.png" alt="Schematic of the RIP belt board" width="700">
</p>

| Ref | Part | Notes |
|---|---|---|
| U2 | LDC1612 | 2-channel, 28-bit, I²C |
| U1 | XIAO nRF52840 | BLE + LiPo charging; DNP, hand-soldered |
| C5, C6 | 2.2 nF C0G | Tank capacitors at the LDC1612 inputs. Must be C0G: X7R drifts with temperature and shifts f₀. |
| C3, C4 | 1 µF, 100 nF | LDC1612 supply decoupling |
| R1, R2 | 4.7 kΩ | I²C pull-ups |
| R3 | 10 kΩ | ADDR pin, sets the I²C address |
| J1 / J2 / J3 | PicoBlade 1.25 mm | Thoracic belt / abdominal belt / battery |

The LDC1612 sits at I²C address `0x2A`, which is the address used in `firmware.ino`.

**Layout:** bottom-layer ground plane; short belt traces kept away from digital signals, since any stray capacitance becomes part of the tank; decoupling within ~1 mm of the supply pins.

<p align="center">
  <img src="../docs/images/pcb_layout.png" alt="PCB layout in KiCad" width="600">
</p>

## BOM

| Ref | Value | Footprint | LCSC |
|---|---|---|---|
| C3 | 1 µF | 0603 | C15849 |
| C4 | 100 nF | 0603 | C14663 |
| C5, C6 | 2.2 nF C0G | 0603 | C76601 |
| J1–J3 | Molex 53048-0210 | PicoBlade 1×02 horizontal | C505099 |
| R1, R2 | 4.7 kΩ | 0603 | C23162 |
| R3 | 10 kΩ | 0603 | C25804 |
| U2 | LDC1612DNTR | WSON-12 4×4 mm | C1847959 |

Not assembled: XIAO nRF52840, 3.7 V 300 mAh LiPo. Full costs are in the [main README](../README.md#cost).

## Ordering (JLCPCB)

Upload `production/RIP_Belt_LDC1612.zip`, enable top-side assembly and add `bom.csv` and `positions.csv`. Check LDC1612 pin 1 and connector orientation in the placement preview. The reference order (5 PCBs, 2 assembled) cost $24.48 including shipping to Poland and customs. (Check that JLCPCB's automatically placed tooling holes aren't under the XIAO footprint. In my case, I had to adjust the tooling hole.)

## Assembly

Solder the XIAO, then plug the belts into J1/J2 (belt polarity doesn't matter). **Check the battery plug against J3 before connecting it.** Wire order on PicoBlade-style cables varies between sellers.

**Power:** there is no switch. The board runs whenever it has power, from the XIAO's USB-C port or from the battery. The XIAO charges the battery while USB-C is connected.

## Regenerating production files

Use the Fabrication Toolkit plugin; its settings are in `fabrication-toolkit-options.json`. Keep U1 excluded (DNP) and check that the LCSC numbers carry over into `bom.csv`.