#include <DS3231Health.h>
#include <assert.h>
#include <stdio.h>
TwoWire Wire;
int main() {
  Wire.address=0x68;
  DS3231Health device;
  auto r=Wire.regs;
  DS3231Health::Snapshot s;
  float low, high;
  assert(!device.range(low, high));
  r[15]=0x87; r[16]=0x80; r[17]=0xff; r[18]=0xc0;
  assert(device.sample(s) && s.celsius()==-0.25f && s.aging==-128);
  assert(s.oscillatorStopped && s.busy && s.alarm1 && s.alarm2);
  r[17]=25; r[18]=128; r[16]=127;
  assert(device.sample(s) && s.celsius()==25.5f && s.aging==127);
  assert(device.range(low,high) && low==-0.25f && high==25.5f);
  r[17]=86; assert(!device.sample(s) && s.celsius()==25.5f);
  assert(Wire.writes==0 && r[15]==0x87);
  device.resetRange(); assert(!device.range(low,high));
  r[17]=0; Wire.shortRead=true; assert(!device.sample(s));
  Wire.nack=true; assert(!device.sample(s));
  puts("DS3231Health simulation passed");
}
