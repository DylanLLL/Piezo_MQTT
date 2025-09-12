import serial
import csv
import time
import re

# --- Adjust these based on your system ---
SERIAL_PORT = "/dev/ttyUSB0"   # e.g., COM3 on Windows, /dev/ttyUSB0 or /dev/ttyACM0 on Linux
BAUD_RATE = 115200
CSV_FILE = "energy_log.csv"

# def make_csv():
#     with open(CSV_FILE, mode="a", newline="") as file:
#         writer = csv.writer(file)

#         # Write header if file is empty
#         if file.tell() == 0:
#             writer.writerow(["Timestamp", "EnergyLevel"])

#         try:
#             while True:
#                 line = ser.readline().decode("utf-8", errors="ignore").strip()
#                 if line:
#                     print(line)  # show raw serial line

#                     # Look for "Energy Level: X.YZ"
#                     match = re.search(r"Energy Level:\s*([0-9.]+)", line)
#                     if match:
#                         energy = float(match.group(1))
#                         timestamp = time.strftime("%Y-%m-%d %H:%M:%S")
#                         writer.writerow([timestamp, energy])
#                         file.flush()  # ensure data is saved
#                         print(f"Logged: {timestamp}, {energy}")
        
#         except KeyboardInterrupt:
#             print("\nLogging stopped by user.")        

#         finally:
#             ser.close()

def main():
    # Open serial connection
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    print(f"Connected to {SERIAL_PORT} at {BAUD_RATE} baud.")

    try:
        while True:
            line = ser.readline().decode("utf-8", errors="ignore").strip()
            if line:
                print(line)

    except KeyboardInterrupt:
        print("\nProgram stopped by user.")

    finally:
        ser.close()
        print("Serial connection closed.")

if __name__ == "__main__":
    main()
