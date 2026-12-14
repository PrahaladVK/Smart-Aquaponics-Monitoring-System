# Smart Aquaponics Monitoring System

My Embedded Systems and IoT mini project (semester IV, MIT World Peace University, 2023-24), built with Shayan Shaikh, Ketavya Chitransh and Hardik Maheshwari.

An Arduino Uno reads the water's pH and temperature and the soil moisture, and sends them to a NodeMCU over serial. The NodeMCU joins your Wi-Fi and shows the latest values on a web page that refreshes every 3 seconds. The page is only reachable on the same network as the NodeMCU.

![The web page](docs/web-page.png)

## Hardware

- Arduino Uno
- NodeMCU (ESP8266)
- Gravity analog pH sensor, on A0
- DS18B20 waterproof temperature sensor, on pin 2, with a pull-up resistor between data and 5V
- Soil moisture sensor, on A1
- 12V power supply, breadboard, jumper wires

The Uno's TX and RX (pins 1 and 0) go to the NodeMCU's RX and TX, and the boards share ground. The Uno's TX is 5V and the NodeMCU's RX is 3.3V, so a voltage divider on that wire is safer.

![Circuit diagram](docs/circuit.png)

## Setup

1. Install the Arduino IDE, add the ESP8266 boards (Boards Manager URL `https://arduino.esp8266.com/stable/package_esp8266com_index.json`), and install the libraries ArduinoJson (version 7), OneWire and DallasTemperature.
2. Upload `arduino/arduino.ino` to the Uno. Disconnect the wires on pins 0 and 1 while uploading, because the upload uses the same serial pins.
3. Copy `node/secrets.example.h` to `node/secrets.h` and fill in your Wi-Fi name and password. `secrets.h` is ignored by git.
4. Upload `node/node.ino` to the NodeMCU (board "NodeMCU 1.0 (ESP-12E Module)").
5. Open the NodeMCU's serial monitor at 9600 baud. It prints the address to open, for example `http://192.168.1.42`.

To calibrate the pH sensor, put the probe in a pH 7 buffer and change `PH_OFFSET` in `arduino/arduino.ino` until it reads 7.

## How the boards talk

Every 2 seconds the Uno sends one line of JSON:

```
{"ph":7.02,"temp":24.50,"moisture":63}
```

`temp` is `null` if the temperature sensor isn't connected, and the page then says so. Moisture is a percentage, where 0 is dry and 100 is in water.

## Report

The full project report, with the problem statement, flow diagram and photos, is in [ESIOT MINI PROJECT REPORT.docx](ESIOT%20MINI%20PROJECT%20REPORT.docx).

## License

[MIT](LICENSE)
