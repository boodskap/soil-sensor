// Runs on a computer: tests/run.sh
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "../firmware/soil_sensor/soil_math.h"

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)
static bool near(float a, float b, float by) { return std::fabs(a - b) <= by; }

int main() {
  uint16_t a[] = {1810, 3000, 1812, 1811, 400};
  CHECK(soil::median(a, 5) == 1811);
  CHECK(soil::median(a, 0) == soil::kNoReading);
  // A probe that fails most of the time counts as failed.
  uint16_t b[] = {1810, soil::kNoReading, soil::kNoReading};
  CHECK(soil::median(b, 3) == soil::kNoReading);

  // 12 bits over 3.6 V: 3755 is 3.3 V
  CHECK(near(soil::probeMv(2048, 3755), 1800, 1));
  // The same soil while the supply has sagged by a tenth gives the same voltage.
  CHECK(near(soil::probeMv(1843, 3380), 1800, 1));
  CHECK(soil::probeMv(10, 3755) == soil::kNoReading);    // no probe
  CHECK(soil::probeMv(3755, 3755) == soil::kNoReading);  // shorted to the supply
  CHECK(soil::probeMv(2048, 0) == soil::kNoReading);

  // With the probe off: D0 cut, then not cut, with the weakest and the strongest resistor inside
  // the chip, and with a sagged supply.
  CHECK(!soil::pulledUp(0, 3755));
  CHECK(!soil::pulledUp(100, 3755));
  CHECK(soil::pulledUp(3755 * 11 / 21, 3755));
  CHECK(soil::pulledUp(3755 * 16 / 26, 3755));
  CHECK(soil::pulledUp(3380 * 11 / 21, 3380));
  CHECK(soil::pulledUp(3755, 3755));

  CHECK(near(soil::moisturePercent(1900, 2500, 1300), 50.0f, 0.01f));
  CHECK(soil::moisturePercent(2900, 2500, 1300) == 0.0f);
  CHECK(soil::moisturePercent(1000, 2500, 1300) == 100.0f);
  CHECK(soil::moisturePercent(soil::kNoReading, 2500, 1300) < 0);
  CHECK(soil::moisturePercent(1900, 1300, 2500) < 0);  // set the wrong way round
  CHECK(soil::moisturePercent(1900, 1900, 1900) < 0);

  CHECK(!soil::needsWater(30.0f, 30, false));
  CHECK(soil::needsWater(29.9f, 30, false));
  CHECK(soil::needsWater(34.9f, 30, true));
  CHECK(!soil::needsWater(35.0f, 30, true));
  CHECK(!soil::needsWater(0.0f, 0, false));  // 0 turns it off

  std::printf(failures ? "%d checks failed\n" : "Soil arithmetic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
