# Open-source RIP Breath Sensor

**A low-cost, open-source respiratory inductance plethysmography (RIP) belt system**

Two hand-sewn inductive belts measure chest and abdominal breathing. A small custom PCB reads them, and the waveform streams over Bluetooth Low Energy to your computer.

<p align="center">
  <img src="docs/images/belts_with_enclosure.jpeg" alt="Both sensor belts with the enclosure" width="48%">
  <img src="docs/images/waveform_breathing.png" alt="Dual-channel breathing waveform" width="48%">
</p>
<p align="center">
  <em>Left: both belts, with the enclosure on the thoracic belt. Right: normal breathing at rest. Channel 1: thoracic belt. Channel 2: abdominal belt.</em>
</p>

---

## Why this project exists

RIP is one of the most precise ways to measure breathing without touching the airway. There is no mask, no nasal cannula and no electrodes, just two elastic belts. Each belt carries a sinusoidal wire loop. As you breathe, the cross-section of your chest or abdomen changes, so the loop's inductance changes with it. Because the chest and abdomen are measured separately, RIP shows more than breathing rate: it also shows *how* someone breathes, such as chest vs. belly breathing or the two moving out of sync. That is why sleep labs and respiratory researchers use it.

The problem is the price. Clinical RIP hardware is built and priced for hospitals:

- A single clinical RIP belt with its processor sells for **several hundred US dollars** [1], and you need two (thorax and abdomen).
- The belts only work when plugged into a compatible polysomnography (PSG) recording system. Some are sold only to physicians or on a physician's order.
- Cheaper educational respiration belts exist, but they use pressure or strain sensing rather than inductance [2].

So hobbyists, students and independent researchers have had almost no way to work with real RIP data.

**The goal of this project:** a complete two-belt RIP system that costs as little as possible and that anyone with basic soldering and sewing skills can build by following this repo.

### Design principles

- **Cheap, available parts.** Every PCB component has an LCSC part number, so JLCPCB can assemble the board for you.
- **No special tools for the belts.** Elastic band, thin silicone-insulated copper wire, a needle, snap fasteners and a clasp.
- **One proven sensing chip.** The TI LDC1612 does all the analog work: it drives the LC tank and digitizes the frequency with 28-bit resolution.
- **Wireless and battery powered.** The XIAO nRF52840 handles BLE and LiPo charging.
- **Fully open.** Schematic, PCB, enclosure, firmware and software are all in this repo.

> **This is not a medical device.** It is a hobby and research tool and is not intended for diagnosis, monitoring of patients or any clinical decision.

---

## How it works

```
Belt 1 (thorax)  ─┐
                  ├─► LDC1612 ──I²C──► XIAO nRF52840 ──BLE──► PC ──► live waveform
Belt 2 (abdomen) ─┘
                                        ▲
                               3.7 V 300 mAh LiPo
```

1. Each belt is a single-turn inductor of about **1.7–1.9 µH**. It is connected in parallel with a 2.2 nF C0G capacitor to form an LC tank that resonates near **2.5 MHz**:

   f₀ = 1 / (2π √(LC))

   Both figures are calculated from the raw readings (see [firmware/README.md](firmware/README.md#from-raw-counts-to-frequency)).
2. When you inhale, the loop's cross-section grows and its inductance changes, which shifts the resonant frequency.
3. The LDC1612 measures both channels' frequencies with 28-bit resolution, and the XIAO reads both channels about **10 times per second**. That is plenty for breathing, which is roughly 0.1 to 1 Hz.
4. The XIAO nRF52840 packs both raw readings into a BLE notification.
5. A Python script on the PC receives them, plots both channels in real time and saves them to a CSV file.

---

## Cost

The complete two-belt system cost **about 220 PLN (≈ $60)**. That is roughly one sixth of the price of a *single* clinical RIP belt [1]. The total also includes spares: 3 bare PCBs and 1 extra assembled board, plus most of the wire and elastic.

| Item | Bought | Paid (PLN) | ≈ USD |
|---|---|---|---|
| JLCPCB order: 5 PCBs, 2 of them assembled (PCB $2.00, assembly $16.40, shipping $1.50, customs $4.58) | 1 order | ≈ 90.60 | 24.48 |
| Seeed Studio XIAO nRF52840 | 1 | 43.00 | 11.60 |
| LiPo battery, 3.7 V, 300 mAh (incl. shipping) | 1 | 20.66 | 5.60 |
| 1.25 mm PicoBlade-compatible cables (sold as "micro JST") | 2 | 17.50 | 4.70 |
| 30 AWG tinned copper wire, silicone-insulated | 50 m (~2.8 m used) | 11.61 | 3.10 |
| Elastic band | 3 m | 15.80 | 4.30 |
| Metal snap fasteners | 1 pack | 10.00 | 2.70 |
| Metal clasp (abdominal belt) | 1 | 9.90 | 2.70 |
| PET-G filament for the enclosure | ~15 g | < 4 | < 1 |
| **Total** | | **≈ 220** | **≈ 60** |

*These are the prices I paid in 2026, converted at about 3.7 PLN per USD. Your costs will depend on the shop, shipping and customs. The PCB components (LDC1612, passives, connectors) are included in the JLCPCB assembly price

---

## Repository layout

| Folder | Contents |
|---|---|
| [`hardware/`](hardware/) | KiCad project, schematic PDF, Gerbers, BOM and pick-and-place files for JLCPCB |
| [`belts/`](belts/) | Step-by-step guide to sewing the inductive belts |
| [`enclosure/`](enclosure/) | Blender source and STL files for the 3D-printed case |
| [`firmware/`](firmware/) | Arduino sketch for the XIAO nRF52840 |
| [`software/`](software/) | Python BLE receiver and live plotter |
| [`data/`](data/) | Example recordings: normal breathing, diaphragmatic breathing, talking |
| [`docs/`](docs/) | Images |

---

## Build it

1. **Order the PCB.** Upload the files from `hardware/production/` to JLCPCB with assembly enabled. See [hardware/README.md](hardware/README.md).
2. **Solder the XIAO.** It mounts directly on the board via its castellated pads.
3. **Make the belts.** Follow [belts/README.md](belts/README.md).
4. **Print the enclosure.** The STL files are in [enclosure/](enclosure/).
5. **Flash the firmware.** See [firmware/README.md](firmware/README.md).
6. **Run the receiver.**
   ```bash
   cd software
   pip install -r requirements.txt
   python receiver.py
   ```

---

## Hardware summary

| Parameter | Value |
|---|---|
| Channels | 2 (thorax, abdomen) |
| Sensing IC | TI LDC1612, 28-bit, I²C |
| Belt inductance | ~1.7–1.9 µH (calculated from the readings) |
| Tank capacitor | 2.2 nF C0G per channel |
| Resonant frequency | ~2.5 MHz |
| Output data rate | ~10 Hz per channel |
| Microcontroller | Seeed Studio XIAO nRF52840 (BLE 5) |
| Battery | LiPo, 3.7 V, 300 mAh |
| Power | No switch: the sensor runs whenever it has power from USB-C or the battery (will be changed in later versions) |
| Connectors | Molex PicoBlade 1.25 mm, 2-pin (53048-0210, LCSC C505099): J1, J2 belts, J3 battery |
| Belt wire | 30 AWG tinned copper, silicone-insulated |
| PCB | 2-layer, designed in KiCad, made by JLCPCB |

---

## Limitations

This is version 1 of the project, and it has known weak spots:

- **The abdominal channel is less precise than the thoracic one.** The enclosure sits on the thoracic belt, and the abdominal belt reaches connector J2 through a twisted-pair lead in heat-shrink tubing. That lead is electrically part of the abdominal LC tank. When it moves or bends, its inductance and capacitance change, and that change shows up in the signal together with the breathing.
  <!-- TODO: describe what you actually see: noise, motion artifacts, smaller amplitude, drift? -->
- **The output is raw and uncalibrated.** The device reports raw frequency counts. They show the timing, rhythm and shape of each breath and how the chest and abdomen move relative to each other. They do not give lung volume in litres. That would need a calibration procedure, which is not implemented yet.
- **Validation is limited.** So far the device has been tested at rest during normal breathing, diaphragmatic breathing and talking (see [`data/`](data/)). It has not yet been tested during movement, sleep or exercise.
- **Hand-made belts vary.** A belt's inductance depends on its length, the pitch of the sinusoid and the stitching, so no two belts are identical. The ~1.7–1.9 µH and ~2.5 MHz figures are estimates. They are calculated from the raw readings using the LDC1612's internal clock, whose frequency can vary from chip to chip.
- **This is not a medical device** and must not be used for diagnosis or patient monitoring.

---

## Future plans

### Two-device version: an independent abdominal belt

The most direct fix for the abdominal-channel problem is to remove the long lead entirely and give the abdominal belt its own device: a second PCB, XIAO nRF52840, battery and enclosure, mounted directly on the abdominal belt like the thoracic one.

This adds little cost. JLCPCB assembles a minimum of two boards per order, so the second assembled board, the most expensive part of the build, is already paid for. The extra parts are:

| Item | Paid (PLN) | ≈ USD |
|---|---|---|
| Seeed Studio XIAO nRF52840 | 43.00 | 11.60 |
| LiPo battery, 3.7 V, 300 mAh | 20.66 | 5.60 |
| PET-G for a second enclosure (~15 g) | < 4 | < 1 |
| **Extra cost of the second device** | **≈ 65** | **≈ 18** |

The belt cable that now runs to J2 and the snaps from the same pack can be reused, so a fully independent two-device system comes to about **285 PLN (≈ $77)**.

**The challenge is synchronization.** Each device runs on its own clock, so in long recordings the two data streams slowly drift apart. Then the thoracic and abdominal signals no longer line up in time, and that alignment is exactly what makes two-belt RIP useful. Possible approaches:

- Tag every sample with an on-device sample counter or timestamp, and realign the two streams on the PC.
- Have the PC send periodic sync markers to both devices.
- Let one XIAO collect the other's data over BLE and send a single, already-aligned stream to the PC.

### Other plans

- [ ] Calibration procedure to convert frequency to relative volume
- [ ] On-device breathing-rate estimation
- [ ] Edge AI on the nRF52840 (breathing-pattern classification)
- [ ] More durable and washable belt construction
- [ ] Testing on more people and in more situations (movement, sleep)

Contributions, builds and feedback are welcome. Please open an issue and show your build!

---

## License

The hardware (`hardware/`, `enclosure/`, `belts/`) is licensed under [CERN-OHL-W v2](hardware/LICENSE). Everything else is under the [MIT License](LICENSE).


## Author

Ignacy Szafranek

---

### References

[1] Ambu RIPmate Pediatric Inductance Belt, Abdomen (belt, cable and processor), listed at $328.04: https://mfimedical.com/products/ambu-ripmate-pediatric-inductance-belt-abdomen?srsltid=AY6E962p1ehUZ5o7rLBYtCrk2UqME3CFeYLBx2NAJ93MMkhUA5r-Eu4E
[2] Vernier Respiration Monitor Belt (used with a gas pressure sensor): https://www.vernier.com/product/rmb/