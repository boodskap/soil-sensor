// Solar soil moisture sensor: Seeed XIAO nRF52840 + Wio-SX1262 + capacitive soil probe.
// Measures how wet the soil is and says when the plant needs water. Sleeping, radio, LoRaWAN and
// settings are in sensor_node.h, which every sensor product shares.
#include "sensor_node.h"
#include "soil_math.h"

// The only analog pin that the radio does not use. The radio board still has a resistor to 3.3 V and
// a button on it, so the XIAO's D0 pin must be cut before the boards are joined. See the README.
constexpr uint8_t PIN_PROBE = D0;
constexpr uint8_t PIN_PROBE_POWER = D6;  // PNP transistor: LOW switches the probe on

uint16_t measureProbe() {
  uint16_t readings[15];
  // 0 to 3.6 V, because a dry probe and the supply can both be above 3.0 V
  analogReference(AR_INTERNAL);
  const uint32_t rawOff = analogRead(PIN_PROBE);
  if (soil::pulledUp(rawOff, analogReadVDD())) {  // D0 was not cut: no reading beats a wrong one
    analogReference(AR_INTERNAL_3_0);
    return soil::kNoReading;
  }
  // The pin has been held at 0 V, so the probe's output starts from there and settles quickly.
  pinMode(PIN_PROBE, INPUT);
  digitalWrite(PIN_PROBE_POWER, LOW);
  delay(500);
  for (uint16_t& r : readings) {
    const uint32_t raw = analogRead(PIN_PROBE);
    r = soil::probeMv(raw, analogReadVDD());
    delay(10);
  }
  analogReference(AR_INTERNAL_3_0);  // what sensor_node.h reads the battery with
  digitalWrite(PIN_PROBE_POWER, HIGH);
  pinMode(PIN_PROBE, INPUT_PULLDOWN);
  return soil::median(readings, sizeof(readings) / sizeof(readings[0]));
}

void prepareSensor() {
  digitalWrite(PIN_PROBE_POWER, HIGH);
  pinMode(PIN_PROBE_POWER, OUTPUT);
  digitalWrite(PIN_PROBE_POWER, HIGH);
  pinMode(PIN_PROBE, INPUT_PULLDOWN);
}

void measure(sensorlink::Report& report, float chipC) {
  static bool dry = false;
  const uint16_t mv = measureProbe();
  const float percent = soil::moisturePercent(mv, setting(sensorlink::kDryMv), setting(sensorlink::kWetMv));
  if (percent >= 0) report.values.add(sensorlink::kSoilMoisture, lroundf(percent * 10));
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));
  if (percent >= 0) {
    dry = soil::needsWater(percent, setting(sensorlink::kThreshold), dry);
    report.values.add(sensorlink::kNeedsWater, dry);
  }
  if (mv != soil::kNoReading) report.values.add(sensorlink::kVoltage, mv);  // for the calibration
}

void setup() { beginNode(); }
void loop() { runNode(); }
