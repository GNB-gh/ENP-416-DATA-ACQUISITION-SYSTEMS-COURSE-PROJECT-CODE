import serial
import csv
from datetime import datetime

# --- Adjust for your setup ---
PORT = "COM6"        # Windows: COM3, COM4, etc. | Linux/Mac: /dev/ttyUSB0 or /dev/ttyACM0
BAUD = 9600
FILENAME = "attendance.csv"
# -----------------------------

ser = serial.Serial(PORT, BAUD)

# Open CSV file
with open(FILENAME, mode="w", newline="") as file:
    writer = csv.writer(file)

    # Write header
    writer.writerow(["Timestamp", "Seat", "Status", "Total"])

    print(f"✅ Logging started... Saving to {FILENAME}")

    try:
        while True:
            line = ser.readline().decode("utf-8").strip()
            if line:
                parts = line.split(",")  # Arduino sends CSV
                if len(parts) == 3:      # Seat,Status,Total
                    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                    writer.writerow([timestamp] + parts)
                    file.flush()  # Ensure data is saved immediately
                    print(timestamp, parts)
    except KeyboardInterrupt:
        print("🛑 Logging stopped.")
