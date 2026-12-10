// DIY RIP breath sensor: reads both belts from the LDC1612
// and sends them to the PC over Bluetooth about 10 times per second.

#include <bluefruit.h>
#include <Wire.h>

const uint8_t LDC = 0x2A; // I2C address of the LDC1612

// Bluetooth IDs the PC receiver looks for (bytes are stored in reverse order)
// Service: 19B10000-E8F2-537E-4F6C-D104768A1214
// Data:    19B10002-E8F2-537E-4F6C-D104768A1214
uint8_t const SERVICE_ID[] = { 0x14, 0x12, 0x8a, 0x76, 0x04, 0xd1, 0x6c, 0x4f, 0x7e, 0x53, 0xf2, 0xe8, 0x00, 0x00, 0xb1, 0x19 };
uint8_t const DATA_ID[]    = { 0x14, 0x12, 0x8a, 0x76, 0x04, 0xd1, 0x6c, 0x4f, 0x7e, 0x53, 0xf2, 0xe8, 0x02, 0x00, 0xb1, 0x19 };

BLEService service(SERVICE_ID);
BLECharacteristic data(DATA_ID);

void ldcWrite(uint8_t reg, uint16_t value) {
  Wire.beginTransmission(LDC);
  Wire.write(reg);
  Wire.write(value >> 8);
  Wire.write(value & 0xFF);
  Wire.endTransmission();
}

uint16_t ldcRead(uint8_t reg) {
  Wire.beginTransmission(LDC);
  Wire.write(reg);
  Wire.endTransmission();
  Wire.requestFrom(LDC, (uint8_t)2);
  uint16_t high = Wire.read();
  uint16_t low = Wire.read();
  return (high << 8) | low;
}

// Raw reading of one belt (0 = chest, 1 = belly). Higher number = higher frequency.
uint32_t readBelt(uint8_t belt) {
  uint16_t high = ldcRead(belt * 2);     // the high part must be read first
  uint16_t low = ldcRead(belt * 2 + 1);
  return ((uint32_t)(high & 0x0FFF) << 16) | low; // top 4 bits are error flags, drop them
}

// 0 = failed read, 0x0FFFFFFF = the LDC1612 could not measure
bool isValid(uint32_t value) {
  return value != 0 && value != 0x0FFFFFFF;
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  delay(100);

  // LDC1612 setup, same settings for both belts
  ldcWrite(0x1C, 0x8000); // reset
  delay(100);
  for (uint8_t belt = 0; belt < 2; belt++) {
    ldcWrite(0x08 + belt, 0x2000); // measurement time
    ldcWrite(0x10 + belt, 0x0400); // settling time
    ldcWrite(0x14 + belt, 0x1001); // clock divider
    ldcWrite(0x1E + belt, 0xF800); // drive current (this value worked for my belts)
  }
  ldcWrite(0x1B, 0x820D); // measure both belts in turn
  ldcWrite(0x1A, 0x1401); // start measuring

  // Bluetooth setup
  Bluefruit.begin();
  Bluefruit.setName("XIAO_BLE");
  service.begin();
  data.setProperties(CHR_PROPS_NOTIFY);
  data.setPermission(SECMODE_OPEN, SECMODE_OPEN);
  data.setFixedLen(8); // two 4-byte numbers: chest, belly
  data.begin();

  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addService(service);
  Bluefruit.ScanResponse.addName(); // the name does not fit next to the service ID
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.start(0); // advertise forever
}

void loop() {
  uint32_t belts[2] = { readBelt(0), readBelt(1) };

  // "chest,belly" for the Arduino Serial Plotter
  Serial.print(belts[0]);
  Serial.print(',');
  Serial.println(belts[1]);

  // Send to the PC (skipped if a reading is bad; does nothing if no PC is connected)
  if (isValid(belts[0]) && isValid(belts[1])) {
    data.notify(belts, sizeof(belts));
  }

  delay(100); // about 10 readings per second
}