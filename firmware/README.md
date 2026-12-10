# Firmware

Arduino sketch for the Seeed Studio XIAO nRF52840. It reads both belts from the LDC1612 and sends them over Bluetooth about 10 times per second.

## Upload

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. In **File → Preferences → Additional Boards Manager URLs**, add:
   ```
   https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json
   ```
3. In **Tools → Board → Boards Manager**, install **Seeed nRF52 Boards**.
   (Not "Seeed nRF52 mbed-enabled Boards". The sketch needs the Bluefruit library from the first one.)
4. Select **Tools → Board → Seeed XIAO nRF52840** and your USB port.
5. Open `firmware.ino` and upload it to the board.

## Check that it works

Open **Tools → Serial Plotter** at 115200 baud. You should see two lines (chest and belly) moving as you breathe.

<p align="center">
  <img src="../docs/images/serial_plotter.png" alt="Arduino Serial Plotter showing the two belt channels" width="600">
</p>

## What it sends

The sensor advertises as `XIAO_BLE`. Every reading is one 8-byte Bluetooth notification: two unsigned 32-bit numbers (chest, belly), little-endian.

| | UUID |
|---|---|
| Service | `19B10000-E8F2-537E-4F6C-D104768A1214` |
| Data | `19B10002-E8F2-537E-4F6C-D104768A1214` |

The numbers are raw frequency counts from the LDC1612, not calibrated units.

## From raw counts to frequency

The LDC1612 reports each belt's frequency as a fraction of its reference clock:

f_sensor = FIN_DIVIDER × f_ref × DATA / 2²⁸

With this firmware, `FIN_DIVIDER` = 1 and `f_ref` is the LDC1612's internal oscillator, which is 43.4 MHz typical (35 to 55 MHz, depending on the chip). From that frequency and the 2.2 nF tank capacitor, the belt inductance is:

L = 1 / ((2π f_sensor)² × C)

| | Raw reading | f_sensor | L |
|---|---|---|---|
| Thorax | ~16.05 M | ~2.6 MHz | ~1.7 µH |
| Abdomen | ~15.34 M | ~2.5 MHz | ~1.9 µH |

These values assume the typical 43.4 MHz clock. Across the oscillator's full range, the frequency could be anywhere from about 2.0 to 3.3 MHz and the inductance from about 1.1 to 2.9 µH. Stray capacitance in the lead and on the PCB adds to the 2.2 nF, so the real inductance is slightly lower. A breath changes the reading by roughly 0.2 to 0.5 %.

The LDC1612 itself converts much faster than the output rate: about 3.4 ms per channel with these settings, or ~150 readings per second per channel. The rate you see (~10 Hz) is set by `delay(100)` in `loop()`.

## If something is wrong

- **A belt reads `0` or `268435455`:** the LDC1612 can't measure that belt. Check the connector and snaps. If the belt is fine, try a different drive current: change the value `0xF800` written to register `0x1E + belt` in `setup()`. Your belts may need a different value than mine.
- **Faster or slower readings:** change `delay(100)` at the end of `loop()`.