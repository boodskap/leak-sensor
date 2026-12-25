// What the leak sensor decides, without any Arduino code, so that it can be tested on a computer.
#pragma once
#include <stdint.h>

constexpr int32_t PULL_UP_KOHM = 4700;  // from 3V3 to the pin
constexpr int32_t SERIES_KOHM = 100;    // from the pin to the contacts
constexpr int32_t SUPPLY_MV = 3300;

// The resistance between the contacts, from the voltage at the pin.
inline int32_t contactKohm(int32_t mv) {
  if (mv < 0) mv = 0;
  // Dry contacts read close to the supply, which is more than the converter can show.
  if (mv >= 2950) return INT32_MAX;
  const int32_t kohm = PULL_UP_KOHM * mv / (SUPPLY_MV - mv) - SERIES_KOHM;
  return kohm > 0 ? kohm : 0;
}

// Says whether it is wet. It takes twice the resistance to call it dry again, so that a drying
// puddle does not make it change its mind all the time.
inline bool isWet(bool wasWet, int32_t kohm, int32_t limitKohm) {
  if (limitKohm < 10) limitKohm = 10;
  if (limitKohm > 10000) limitKohm = 10000;
  return kohm < (wasWet ? 2 * limitKohm : limitKohm);
}

// The self-test empties the 10 nF capacitor at the pin and looks again after 2 ms. Through 4.7 M it
// has hardly begun to fill. If it is full, something else holds the pin up, most likely the radio
// board's own 10 k resistor because the XIAO's D0 pin was not cut, and no water could be felt.
constexpr uint32_t PIN_TEST_MS = 2;
inline bool pinHeldUp(int32_t mvAfterTest) { return mvAfterTest > 1500; }

// Remembers what is so and what the receiver has been told.
class LeakReport {
 public:
  explicit LeakReport(uint32_t remindMs) : remindMs_(remindMs) {}

  bool wet() const { return wet_; }
  void set(bool wet, uint32_t now) {
    if (wet && !wet_) {
      wetSince_ = nextBeep_ = now;
      old_ = false;
    }
    wet_ = wet;
  }

  // A report is on its way. Water that comes while it is being sent is told with the next one.
  void sending() { sent_ = wet_; }
  void sentResult(bool delivered, uint32_t now) {
    if (!delivered) return;
    told_ = sent_;
    toldAt_ = now;
  }
  bool due(uint32_t now) const { return wet_ != told_ || (wet_ && now - toldAt_ >= remindMs_); }

  // Every 10 seconds in the first hour of a leak, and then every minute.
  bool beepDue(uint32_t now) {
    if (!wet_ || static_cast<int32_t>(now - nextBeep_) < 0) return false;
    if (now - wetSince_ >= 3600000UL) old_ = true;
    nextBeep_ = now + (old_ ? 60000UL : 10000UL);
    return true;
  }

 private:
  uint32_t remindMs_;
  bool wet_ = false, sent_ = false, told_ = false;
  bool old_ = false;  // the leak has lasted over an hour
  uint32_t wetSince_ = 0, toldAt_ = 0, nextBeep_ = 0;
};
