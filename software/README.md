# Software

`receiver.py` connects to the sensor over Bluetooth, shows both belts live and saves every reading to a CSV file.

## Run

You need Python 3 and a computer with Bluetooth.

```bash
pip install -r requirements.txt
python receiver.py
```

Power the sensor first: connect the battery or a USB-C cable. There is no switch. Close the plot window (or press Ctrl+C) to stop.

<p align="center">
  <img src="../docs/images/waveform_breathing.png" alt="Live plot of the thoracic and abdominal channels" width="500">
</p>

## Output

Each session creates a new file, e.g. `rip_20261204_153000.csv`:

```
time_s,thorax,abdomen
1.528,16057886,15407936
1.646,16057764,15408348
```

- `time_s`: seconds since the start of the recording (measured on the PC)
- `thorax`, `abdomen`: raw readings from the two belts

The values are raw frequency counts, not volume. They show the timing and shape of each breath. What you do with them (filtering, breathing rate, chest vs. belly) is up to you.

