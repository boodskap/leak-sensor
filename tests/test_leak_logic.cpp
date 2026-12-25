#include "../firmware/leak_sensor/leak_logic.h"

#include <cstdio>
#include <cstdlib>
#include <initializer_list>

#define CHECK(x) do { if (!(x)) { printf("Line %d: %s\n", __LINE__, #x); exit(1); } } while (0)

// The voltage at the pin for a resistance between the contacts
int32_t pinMv(int32_t kohm) { return static_cast<int64_t>(SUPPLY_MV) * (kohm + SERIES_KOHM) / (kohm + SERIES_KOHM + PULL_UP_KOHM); }

int main() {
  // The resistance comes back out of the voltage.
  for (int32_t kohm : {0, 10, 100, 500, 1000, 3000, 10000}) CHECK(abs(contactKohm(pinMv(kohm)) - kohm) <= 5 + kohm / 100);
  CHECK(contactKohm(3000) == INT32_MAX && contactKohm(-5) == 0);

  // Tap water and purified water are wet, dry contacts are not, and in between it does not flicker.
  CHECK(isWet(false, contactKohm(pinMv(20)), 1000));
  CHECK(isWet(false, contactKohm(pinMv(500)), 1000));
  CHECK(!isWet(false, contactKohm(3000), 1000) && !isWet(true, contactKohm(3000), 1000));
  CHECK(!isWet(false, 1500, 1000) && isWet(true, 1500, 1000) && !isWet(true, 2500, 1000));
  CHECK(!isWet(false, INT32_MAX, 1000000) && isWet(false, 5, -7));  // silly settings do no harm

  for (uint32_t t0 : {0u, 1000000u, 0xFFFFF000u}) {  // the last one: the clock starts over
    LeakReport leak(600000);
    CHECK(!leak.due(t0) && !leak.beepDue(t0));
    leak.set(true, t0);
    CHECK(leak.due(t0) && leak.beepDue(t0) && !leak.beepDue(t0 + 9999) && leak.beepDue(t0 + 10000));
    leak.sending();
    leak.sentResult(false, t0 + 1000);
    CHECK(leak.due(t0 + 1000));  // nobody heard it
    leak.sending();
    leak.sentResult(true, t0 + 6000);
    CHECK(!leak.due(t0 + 6000) && !leak.due(t0 + 605999) && leak.due(t0 + 606000));  // reminds
    leak.sending();
    leak.set(false, t0 + 607000);  // dries while the report is being sent
    leak.sentResult(true, t0 + 608000);
    CHECK(leak.due(t0 + 608000) && !leak.beepDue(t0 + 608000));
    leak.sending();
    leak.sentResult(true, t0 + 609000);
    CHECK(!leak.due(t0 + 609000) && !leak.due(t0 + 99999999));

    // After an hour it beeps less often, and the next leak starts from the beginning.
    leak.set(true, t0 + 700000);
    int beeps = 0;
    for (uint32_t s = 0; s < 7200; s++) beeps += leak.beepDue(t0 + 700000 + s * 1000);
    CHECK(beeps == 360 + 60);
    leak.set(false, t0 + 8000000);
    leak.set(true, t0 + 8100000);
    CHECK(leak.beepDue(t0 + 8100000) && leak.beepDue(t0 + 8110000));
  }
  puts("Leak logic: all good");
}
