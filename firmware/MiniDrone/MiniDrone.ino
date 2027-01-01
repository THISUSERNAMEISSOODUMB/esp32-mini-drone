// ESP32 Dev Module, Arduino-ESP32 3.x. This sketch has NO motor outputs.
// Run python3 pack.py at the repository root before compiling.
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include "Mixer.h"
#include "Page.h"

WebServer server(80);
constexpr uint8_t IMU = 0x68; // MPU6050 with AD0 low
bool hasSensor = false;

bool readRegisters(uint8_t reg, uint8_t *buf, size_t n) {
  Wire.beginTransmission(IMU);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(IMU, n) != n)
    return false;
  for (size_t i = 0; i < n; ++i) buf[i] = Wire.read();
  return true;
}

bool setRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(IMU);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool startSensor() {
  uint8_t id;
  if (!Wire.begin(21, 22, 100000) || !readRegisters(0x75, &id, 1) || id != 0x68)
    return false;
  if (!setRegister(0x6B, 0x01)) return false; // wake up
  delay(100);
  return setRegister(0x1A, 4) && setRegister(0x1B, 0); // low pass, +/-250 deg/s
}

// Poll only for display. No calibration, feedback loop or attitude hold.
bool readGyro(char *json, size_t size) {
  uint8_t b[6];
  if (!hasSensor || !readRegisters(0x43, b, sizeof(b))) return false;
  auto rate = [&b](int i) {
    return static_cast<int16_t>((b[i] << 8) | b[i+1]) / 131.0;
  };
  snprintf(json, size, "[%.1f,%.1f,%.1f]", rate(0), rate(2), rate(4));
  return true;
}

bool readAxis(const char *name, int &out) {
  String value = server.arg(name);
  if (value.isEmpty() || value.length() > 4) return false;
  char *end;
  long n = strtol(value.c_str(), &end, 10);
  if (end != value.c_str() + value.length() || n < -100 || n > 100) return false;
  out = static_cast<int>(n);
  return true;
}

void preview() {
  Sticks s{};
  server.sendHeader("Cache-Control", "no-store");
  if (!readAxis("t", s.throttle) || !readAxis("y", s.yaw) ||
      !readAxis("p", s.pitch) || !readAxis("r", s.roll) || !s.valid()) {
    server.send(400, "text/plain", "Invalid stick position");
    return;
  }
  Preview m = mix(s);
  char gyro[48] = "null";
  readGyro(gyro, sizeof(gyro));
  char response[128];
  snprintf(response, sizeof(response),
           "{\"motors\":[%d,%d,%d,%d],\"gyro\":%s}",
           m.m1, m.m2, m.m3, m.m4, gyro);
  server.send(200, "application/json", response);
}

void setup() {
  Serial.begin(115200);
  hasSensor = startSensor();
  Serial.println(hasSensor ? "MPU6050 detected" : "No MPU6050, mixer still available");
  WiFi.mode(WIFI_AP);
  char password[17];
  snprintf(password, sizeof(password), "%08lx%08lx",
           (unsigned long)esp_random(), (unsigned long)esp_random());
  if (!WiFi.softAP("MiniDrone-Bench", password, 1, false, 1)) {
    Serial.println("Could not start Wi-Fi. Reset the board.");
    return;
  }
  server.on("/", HTTP_GET, []() {
    server.sendHeader("Cache-Control", "no-store");
    server.send_P(200, "text/html; charset=utf-8", PAGE);
  });
  server.on("/preview", HTTP_GET, preview);
  server.begin();
  Serial.printf("Wi-Fi: MiniDrone-Bench   Password: %s\nOpen http://%s/\n",
                password, WiFi.softAPIP().toString().c_str());
}

void loop() {
  server.handleClient();
  delay(1);
}
