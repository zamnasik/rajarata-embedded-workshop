"""
water_level_dashboard.py
IEEE RAS Rajarata — Embedded Systems Workshop, Stage 05

Reads live "distance_cm,alert_state" lines over serial from the ESP32
(03_final_project_esp32.ino) and renders a live-updating chart + gauge,
matching the site's dashboard mockup.

Setup:
    pip install -r requirements.txt

Usage:
    python water_level_dashboard.py --port COM5         (Windows)
    python water_level_dashboard.py --port /dev/ttyUSB0  (Linux/Mac)

If you don't have hardware connected yet, run with --demo to see the
dashboard working on simulated data.
"""

import argparse
import collections
import sys
import time

import matplotlib.pyplot as plt
import matplotlib.animation as animation
import numpy as np

BAUD_RATE = 115200
HISTORY_LEN = 60           # how many readings to keep on the chart
CONTAINER_HEIGHT_CM = 20.0  # distance reading when "empty" — tune to your setup

# ---------------------------------------------------------------------------
# Data source: either real serial hardware, or a simulated demo feed.
# ---------------------------------------------------------------------------

class SerialSource:
    def __init__(self, port):
        import serial  # pyserial
        self.ser = serial.Serial(port, BAUD_RATE, timeout=1)
        time.sleep(2)  # allow ESP32 to reset after opening the port

    def read(self):
        line = self.ser.readline().decode("utf-8", errors="ignore").strip()
        if not line or "," not in line:
            return None
        try:
            distance_str, alert_str = line.split(",")
            return float(distance_str), int(alert_str)
        except ValueError:
            return None


class DemoSource:
    """Simulated readings so the dashboard can be demoed without hardware."""
    def __init__(self):
        self.t = 0.0

    def read(self):
        self.t += 0.15
        distance = 10 + 6 * np.sin(self.t) + np.random.normal(0, 0.4)
        distance = max(1.0, distance)
        alert = 1 if distance < 8.0 else 0
        time.sleep(0.1)
        return distance, alert


# ---------------------------------------------------------------------------
# Dashboard
# ---------------------------------------------------------------------------

def run_dashboard(source):
    plt.style.use("dark_background")

    fig = plt.figure(figsize=(10, 5), facecolor="#0A0E14")
    fig.canvas.manager.set_window_title("Smart Water Level — Live Dashboard")

    ax_chart = fig.add_axes([0.07, 0.15, 0.58, 0.75])
    ax_gauge = fig.add_axes([0.72, 0.15, 0.24, 0.75])

    for ax in (ax_chart, ax_gauge):
        ax.set_facecolor("#10151F")

    history = collections.deque([0] * HISTORY_LEN, maxlen=HISTORY_LEN)
    line, = ax_chart.plot(range(HISTORY_LEN), list(history), color="#4FA8D8", linewidth=2)
    ax_chart.set_ylim(0, CONTAINER_HEIGHT_CM)
    ax_chart.set_title("Distance to water surface (cm)", color="#96A0B5", fontsize=10)
    ax_chart.tick_params(colors="#545F73")
    for spine in ax_chart.spines.values():
        spine.set_color("#232B3B")

    gauge_text = ax_gauge.text(0.5, 0.5, "--%", ha="center", va="center",
                                fontsize=28, color="#63D9C9", transform=ax_gauge.transAxes)
    gauge_label = ax_gauge.text(0.5, 0.28, "TANK LEVEL", ha="center", va="center",
                                 fontsize=9, color="#545F73", transform=ax_gauge.transAxes)
    alert_text = ax_gauge.text(0.5, 0.75, "", ha="center", va="center",
                                fontsize=11, color="#D8664F", transform=ax_gauge.transAxes)
    ax_gauge.axis("off")

    def update(_frame):
        reading = source.read()
        if reading is None:
            return line, gauge_text
        distance, alert = reading

        history.append(distance)
        line.set_ydata(list(history))

        level_pct = max(0, min(100, (1 - distance / CONTAINER_HEIGHT_CM) * 100))
        gauge_text.set_text(f"{level_pct:.0f}%")
        gauge_text.set_color("#D8664F" if alert else "#63D9C9")
        alert_text.set_text("⚠ ALERT" if alert else "")

        return line, gauge_text, alert_text

    ani = animation.FuncAnimation(fig, update, interval=150, blit=False, cache_frame_data=False)
    plt.show()


def main():
    parser = argparse.ArgumentParser(description="Live water level dashboard")
    parser.add_argument("--port", help="Serial port the ESP32 is connected to (e.g. COM5, /dev/ttyUSB0)")
    parser.add_argument("--demo", action="store_true", help="Run with simulated data, no hardware required")
    args = parser.parse_args()

    if args.demo or not args.port:
        print("Running in DEMO mode (simulated data). Use --port to connect real hardware.")
        source = DemoSource()
    else:
        try:
            source = SerialSource(args.port)
        except Exception as e:
            print(f"Could not open serial port '{args.port}': {e}")
            sys.exit(1)

    run_dashboard(source)


if __name__ == "__main__":
    main()
