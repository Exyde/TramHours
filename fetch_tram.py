import requests
import serial
import time
import unidecode

STOP_NAME = "COMEDIE"
SERIAL_PORT = "COM3"
BAUDRATE = 9600
REFRESH_TIME = 30
URL = f"https://montpellier-tam-api.vercel.app/api/query?stop_name={STOP_NAME}"

def fetch_tram_data():
    try:
        r = requests.get(URL, timeout=5)
        r.raise_for_status()
        data = r.json()

        results = []
        for tram in data.get("result", []):
            line = tram.get("route_short_name", "?")
            headsign = tram.get("trip_headsign", "")
            dep_time = tram.get("departure_time", "?")
            results.append(unidecode.unidecode(f"L{line} {headsign} {dep_time}"))  

        return results[:2] or ["No data", ""]
    except Exception as e:
        return [f"Err:{e.__class__.__name__}", ""]

def main():
    try:
        ser = serial.Serial(SERIAL_PORT, BAUDRATE)
        time.sleep(2)
        print(f"✅ Connected to {SERIAL_PORT}")
    except Exception as e:
        ser = None
        print(f"⚠️ No Arduino detected ({e}). Running in debug mode only.")

    while True:
        trams = fetch_tram_data()
        text = "|".join(trams)
        if ser:
            ser.write((text + "\n").encode('ascii', errors='replace'))
        print("🚌", text)
        time.sleep(REFRESH_TIME)

if __name__ == "__main__":
    main()
