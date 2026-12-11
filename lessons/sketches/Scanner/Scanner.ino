#include <Wire.h>
// Connect only the module named by the current lesson; change wiring with power off.
// The scan checks I2C acknowledgements, not a module's complete functionality.
// It only asks "who is there?" It never turns on servo driver outputs.

// Robot parts we expect on this bus, with every address each one might use.
struct Expected { const char* name; uint8_t first; uint8_t second; };
const Expected kExpected[] = {
  {"Servo driver (PCA9685)", 0x40, 0x40},
  {"Screen (SSD1306 OLED)", 0x3C, 0x3D},
  {"Motion sensor (MPU6050)", 0x68, 0x69},
};

const char* nameFor(int address) {
  switch (address) {
    case 0x40: return "servo driver (PCA9685)";
    case 0x70: return "servo driver all-call (PCA9685 extra address)";
    case 0x3C: case 0x3D: return "screen (SSD1306 OLED)";
    case 0x68: case 0x69: return "motion sensor (MPU6050)";
    case 0x0D: case 0x1E: return "possible magnetometer (compass) on a 10DOF board";
    case 0x76: case 0x77: return "possible barometer (air pressure) on a 10DOF board";
    default: return "unknown device";
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(6, 7); // XIAO D4=SDA, D5=SCL. These numbers are GPIO numbers.
  Wire.setClock(100000); Wire.setTimeOut(25);
}

void loop() {
  Serial.println();
  Serial.println("Scanner lesson: looking for I2C acknowledgements");
  bool seen[128] = {false};
  int found = 0;
  for (int address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    if (Wire.endTransmission() == 0) {
      seen[address] = true;
      Serial.printf("Found 0x%02X  %s\n", address, nameFor(address));
      ++found;
    }
  }
  Serial.println("Checklist:");
  for (const Expected& part : kExpected) {
    bool ok = seen[part.first] || seen[part.second];
    Serial.printf("  [%s] %s\n", ok ? "OK" : "--", part.name);
  }
  Serial.printf("%d responding addresses; not a complete device test.\n", found);
  delay(3000);
}
