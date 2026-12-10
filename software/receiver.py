import asyncio
import csv
import struct
import time
from collections import deque

import matplotlib.pyplot as plt
from bleak import BleakClient, BleakScanner

DEVICE_NAME = "XIAO_BLE"
# Each notification is 8 bytes: thorax (CH0) and abdomen (CH1),
# both unsigned 32-bit integers, little-endian. Raw LDC1612 frequency counts.
DATA_UUID = "19b10002-e8f2-537e-4f6c-d104768a1214"

PLOT_SAMPLES = 300  # how many recent samples the plot shows (~30 s at 10 Hz)
CSV_FILE = time.strftime("rip_%Y%m%d_%H%M%S.csv")

times = deque(maxlen=PLOT_SAMPLES)
thorax = deque(maxlen=PLOT_SAMPLES)
abdomen = deque(maxlen=PLOT_SAMPLES)


async def main():
    print(f"Looking for {DEVICE_NAME}...")
    device = await BleakScanner.find_device_by_name(DEVICE_NAME, timeout=10)
    if device is None:
        print("Sensor not found")
        return

    with open(CSV_FILE, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["time_s", "thorax", "abdomen"])
        start = time.time()

        # Called every time the sensor sends a new pair of readings
        def on_data(_, data):
            ch0, ch1 = struct.unpack("<II", data)
            t = time.time() - start
            writer.writerow([f"{t:.3f}", ch0, ch1])
            times.append(t)
            thorax.append(ch0)
            abdomen.append(ch1)

        async with BleakClient(device) as client:
            print(f"Connected. Saving to {CSV_FILE}. Close the plot window to stop.")
            await client.start_notify(DATA_UUID, on_data)

            # Two separate plots: each belt has its own resonant frequency,
            # so the raw values sit at different levels.
            plt.ion()
            fig, (ax0, ax1) = plt.subplots(2, 1, sharex=True)
            line0, = ax0.plot([], [])
            line1, = ax1.plot([], [], color="tab:orange")
            ax0.set_ylabel("Thorax (raw)")
            ax1.set_ylabel("Abdomen (raw)")
            ax1.set_xlabel("Time (s)")

            while plt.fignum_exists(fig.number) and client.is_connected:
                if times:
                    line0.set_data(list(times), list(thorax))
                    line1.set_data(list(times), list(abdomen))
                    for ax in (ax0, ax1):
                        ax.relim()
                        ax.autoscale_view()
                plt.pause(0.05)           # redraw the window
                await asyncio.sleep(0.05)  # let BLE data arrive

    print(f"Data saved to {CSV_FILE}")


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except KeyboardInterrupt:
        print(f"\nData saved to {CSV_FILE}")