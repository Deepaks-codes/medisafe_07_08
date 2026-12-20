# MediSafe Mobile Dashboard Prototype

A responsive, browser-based dashboard prototype for the MediSafe IoT medicine-storage monitoring concept.

## Run it
1. Extract the ZIP.
2. Open `index.html` in Chrome, Edge, or Firefox.
3. It starts in **Demo Simulation** mode. The readings are simulated; no hardware is required to preview the interface.
4. Use **History & alerts** to inspect sample readings and **Device settings** to change thresholds or try the ESP32 connection.

For the best mobile experience, transfer the folder to a web host or run it from a local development server and open it on your phone.

## Included features
- Responsive mobile and desktop dashboard
- Temperature and humidity cards
- Demo temperature trend chart
- Configurable min/max thresholds
- Out-of-range warning banner and event history
- Test-alert button
- CSV export
- Optional polling of an ESP32 endpoint at `http://ESP32-IP/api/reading`

## Connect the ESP32
1. Install Arduino IDE.
2. Install these Arduino libraries:
   - `OneWire`
   - `DallasTemperature`
   - `DHT sensor library` (Adafruit)
3. Open `firmware/medisafe_esp32.ino`.
4. Set your Wi-Fi name/password in the sketch.
5. Select your ESP32 board and upload.
6. Open Serial Monitor at 115200 baud and note the local IP address.
7. Make sure your phone/computer and ESP32 are on the same Wi-Fi.
8. In Dashboard → Device settings, enter `http://YOUR_ESP32_IP` and press **Connect device**.

The firmware returns JSON from `/api/reading`, for example:
`{"temperature":5.1,"humidity":46.0,"alarm":false}`

### Important connection notes
- The browser must be able to reach the ESP32 on the local network.
- Some browsers restrict local-network requests or mixed-content access when the dashboard is hosted over HTTPS. For a first test, serve the dashboard locally over HTTP on the same network.
- The dashboard uses browser `fetch()` and expects the firmware endpoint shown above.
- The included firmware sample uses DS18B20 on GPIO 4, DHT22 on GPIO 15, buzzer on GPIO 18, and warning LED on GPIO 19.
- This sample firmware does not include OLED or RTC code; those can be added after the core sensor-to-dashboard link works.

## Safety and prototype limitations
- Demo readings are synthetic and are clearly intended for interface testing.
- Thresholds in the UI are illustrative defaults only. Storage limits vary by medicine; follow the product label and validated storage requirements.
- This prototype is not calibrated, validated, or suitable for making medicine-safety decisions. Use a calibrated, independently validated monitoring device for real medicine storage.
- The browser dashboard only records readings while it is open. It is not a cloud database or a guaranteed background alert service.

hardware simulation model : https://app.tinkered.ai/community/41edbda9-c7a9-4ec4-bba6-b89b12c296a7/medisafe

