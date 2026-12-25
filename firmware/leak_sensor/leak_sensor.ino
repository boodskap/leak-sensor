// Leak puck: lies on the floor and tells the home receiver or a LoRaWAN gateway when its metal
// contacts get wet. For a Seeed XIAO nRF52840 with a Wio-SX1262 radio.
//
// The contacts are looked at every second. No current flows through them while they are dry, and
// less than a millionth of an ampere when they are wet, so they hardly corrode.
//
// The XIAO's D0 pin must be cut before the radio board is plugged on: that board has a 10 k resistor
// from D0 to 3V3, against which water can do nothing. The self-test below finds an uncut pin.
#include "sensor_node.h"

#include "leak_logic.h"

constexpr uint8_t PIN_CONTACT = D0;                      // 4.7 M to 3V3, 100 k to the contacts, 10 nF to GND
constexpr uint8_t PIN_BUZZER_A = D6, PIN_BUZZER_B = D7;  // a piezo buzzer between them, 470 ohm in each wire
constexpr uint16_t BUZZER_HZ = 4000;                     // where the PS1240 is loudest

LeakReport leak(REMIND_MS);
bool pinFault = false, sentFault = false, toldFault = false;
uint32_t faultCheckedAt = 0;

int32_t readContactMv() {
  int32_t sum = 0;
  for (int i = 0; i < 4; i++) sum += analogRead(PIN_CONTACT);
  return sum * 3000 / 4 / 4096;  // 3.0 V reference, 12 bits
}

// Finds out whether water could pull the pin down at all.
void testPin() {
  digitalWrite(PIN_CONTACT, LOW);
  pinMode(PIN_CONTACT, OUTPUT);
  delay(1);
  nrf_gpio_cfg_default(g_ADigitalPinMap[PIN_CONTACT]);
  delay(PIN_TEST_MS);
  const bool fault = pinHeldUp(readContactMv());
  // Fill the capacitor again, so that the next look does not take it for water.
  digitalWrite(PIN_CONTACT, HIGH);
  pinMode(PIN_CONTACT, OUTPUT);
  delay(1);
  nrf_gpio_cfg_default(g_ADigitalPinMap[PIN_CONTACT]);
  delay(100);  // and let the contacts pull it down if they are wet
  faultCheckedAt = millis();
  if (fault != pinFault) LOG("%s\n", fault ? "D0 is held up: this puck can't feel water. Was the XIAO's D0 pin cut?" : "D0 is fine again");
  pinFault = fault;
}

bool looksWet() { return isWet(leak.wet(), contactKohm(readContactMv()), setting(sensorlink::kThreshold)); }

// A change counts only if it lasts for a quarter of a second, so that a spark or a mains pulse does not.
void lookAtContacts() {
  const bool now = looksWet();
  if (now == leak.wet()) return;
  for (int i = 0; i < 5; i++) {
    delay(50);
    if (looksWet() != now) return;
  }
  leak.set(now, millis());
  LOG("%s\n", now ? "Water!" : "Dry again");
}

// Drives both ends of the buzzer against each other, which doubles its voltage.
void beep(int times) {
  HwPWM2.setClockDiv(PWM_PRESCALER_PRESCALER_DIV_1);  // 16 MHz
  HwPWM2.setMaxValue(16000000UL / BUZZER_HZ);
  HwPWM2.addPin(PIN_BUZZER_A);
  HwPWM2.addPin(PIN_BUZZER_B);
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(80);
    HwPWM2.begin();
    HwPWM2.writePin(PIN_BUZZER_A, 16000000UL / BUZZER_HZ / 2, false);
    HwPWM2.writePin(PIN_BUZZER_B, 16000000UL / BUZZER_HZ / 2, true);
    delay(120);
    HwPWM2.stop();
    digitalWrite(PIN_BUZZER_A, LOW);
    digitalWrite(PIN_BUZZER_B, LOW);
  }
  HwPWM2.removePin(PIN_BUZZER_A);
  HwPWM2.removePin(PIN_BUZZER_B);
}

void prepareSensor() {
  // Charge at 100 mA in place of 50, so that a 1000 mAh cell is full after a night on the charger.
  pinMode(PIN_CHARGING_CURRENT, OUTPUT);
  digitalWrite(PIN_CHARGING_CURRENT, LOW);
  pinMode(PIN_BUZZER_A, OUTPUT);
  pinMode(PIN_BUZZER_B, OUTPUT);
  digitalWrite(PIN_BUZZER_A, LOW);
  digitalWrite(PIN_BUZZER_B, LOW);
  beep(1);  // proves that the buzzer works
}

// sensor_node.h asks this every second while the sensor sleeps.
bool reportNow() {
  lookAtContacts();
  if (leak.beepDue(millis()) && setting(sensorlink::kBuzzer) && readBatteryMv() >= BATTERY_STOP_MV) beep(3);
  // A puck that can't feel water says so every minute, also when the buzzer is switched off.
  if (pinFault && millis() - faultCheckedAt >= 60000UL) {
    testPin();
    if (pinFault && readBatteryMv() >= BATTERY_STOP_MV) beep(10);
  }
  return leak.due(millis()) || pinFault != toldFault;
}

void measure(sensorlink::Report& report, float chipC) {
  const bool hadFault = pinFault;
  testPin();
  if (pinFault && !hadFault) beep(10);
  lookAtContacts();
  leak.sending();
  sentFault = pinFault;
  report.values.add(sensorlink::kLeak, leak.wet());
  report.values.add(sensorlink::kTemperature, lroundf(chipC * 10));
  report.values.add(sensorlink::kSensorFault, pinFault);
}

void reported(bool delivered) {
  leak.sentResult(delivered, millis());
  if (delivered) toldFault = sentFault;
}

void setup() { beginNode(); }
void loop() { runNode(); }
