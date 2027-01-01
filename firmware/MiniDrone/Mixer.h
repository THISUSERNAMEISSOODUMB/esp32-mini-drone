#pragma once

// Normalized stick inputs. Positive yaw = clockwise viewed from above,
// pitch = nose down, roll = right side down. These are preview values only.
struct Sticks {
  int throttle, yaw, pitch, roll;
  bool valid() const {
    return throttle >= 0 && throttle <= 100 && yaw >= -100 && yaw <= 100 &&
           pitch >= -100 && pitch <= 100 && roll >= -100 && roll <= 100;
  }
};

struct Preview {
  int m1, m2, m3, m4;
};

inline Preview mix(Sticks s) {
  if (!s.valid() || s.throttle == 0) return {0, 0, 0, 0};
  // Leave some margin at low throttle. Each axis adds at most 20 points.
  auto motor = [s](int delta) {
    const int gain = s.throttle < 20 ? s.throttle : 20;
    int n = s.throttle + delta * gain / 100;
    return n < 0 ? 0 : n > 100 ? 100 : n;
  };
  return {
    motor(+s.roll - s.pitch + s.yaw), // M1 front left, CCW
    motor(-s.roll - s.pitch - s.yaw), // M2 front right, CW
    motor(-s.roll + s.pitch + s.yaw), // M3 rear right, CCW
    motor(+s.roll + s.pitch - s.yaw)  // M4 rear left, CW
  };
}
