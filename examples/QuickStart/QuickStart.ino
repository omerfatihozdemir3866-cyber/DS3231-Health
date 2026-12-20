#include <DS3231Health.h>
DS3231Health device;

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Wire.setClock(100000);
}

void loop() {
  DS3231Health::Snapshot s;
  float low, high;
  if (device.sample(s) && device.range(low, high)) {
    Serial.printf("Chip %.2f C, range %.2f..%.2f C, aging %d, OSF %d, busy %d, alarms %d %d\n",
                  s.celsius(), low, high, s.aging, s.oscillatorStopped, s.busy, s.alarm1, s.alarm2);
  } else Serial.println("Read failed or temperature outside supported range");
  delay(65000);
}
