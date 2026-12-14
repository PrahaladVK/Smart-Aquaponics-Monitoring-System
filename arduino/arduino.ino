// Arduino Uno: reads water pH, water temperature and soil moisture, and sends
// them to the NodeMCU over serial as one line of JSON, for example:
//   {"ph":7.02,"temp":24.50,"moisture":63}
// "temp" is null when the DS18B20 is not connected.

#include <ArduinoJson.h>
#include <DallasTemperature.h>
#include <OneWire.h>

const uint8_t TEMP_SENSOR_PIN = 2;
const uint8_t PH_PIN = A0;
const uint8_t MOISTURE_PIN = A1;

// pH = PH_SLOPE * volts + PH_OFFSET. Calibrate PH_OFFSET with a pH 7 buffer.
const float PH_SLOPE = -5.70;
const float PH_OFFSET = 21.34;

// Each pH value is the average of PH_SAMPLES readings, after dropping the
// PH_SAMPLES_DROPPED lowest and highest ones.
const uint8_t PH_SAMPLES = 10;
const uint8_t PH_SAMPLES_DROPPED = 2;

const unsigned long SEND_INTERVAL_MS = 2000;

OneWire oneWire(TEMP_SENSOR_PIN);
DallasTemperature tempSensor(&oneWire);

void setup() {
  Serial.begin(9600);
  tempSensor.begin();
}

void loop() {
  JsonDocument reading;
  reading["ph"] = serialized(String(readPh(), 2));

  float tempC = readTemperature();
  if (tempC == DEVICE_DISCONNECTED_C) {
    reading["temp"] = nullptr;
  } else {
    reading["temp"] = serialized(String(tempC, 2));
  }

  reading["moisture"] = readMoisture();

  serializeJson(reading, Serial);
  Serial.println();
  delay(SEND_INTERVAL_MS);
}

float readPh() {
  int samples[PH_SAMPLES];
  for (uint8_t i = 0; i < PH_SAMPLES; i++) {
    samples[i] = analogRead(PH_PIN);
    delay(30);
  }
  sortAscending(samples, PH_SAMPLES);

  long sum = 0;
  for (uint8_t i = PH_SAMPLES_DROPPED; i < PH_SAMPLES - PH_SAMPLES_DROPPED; i++) {
    sum += samples[i];
  }
  float average = (float)sum / (PH_SAMPLES - 2 * PH_SAMPLES_DROPPED);
  float volts = average * 5.0 / 1024;
  return PH_SLOPE * volts + PH_OFFSET;
}

float readTemperature() {
  tempSensor.requestTemperatures();
  return tempSensor.getTempCByIndex(0);
}

// 0 % is completely dry, 100 % is in water.
int readMoisture() {
  int percent = map(analogRead(MOISTURE_PIN), 0, 1023, 100, 0);
  return constrain(percent, 0, 100);
}

void sortAscending(int values[], uint8_t count) {
  for (uint8_t i = 1; i < count; i++) {
    int value = values[i];
    int j = i - 1;
    while (j >= 0 && values[j] > value) {
      values[j + 1] = values[j];
      j--;
    }
    values[j + 1] = value;
  }
}
