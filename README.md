# ESP32 Mini Drone

A phone-controlled quadcopter project, starting with the controller. Two thumbsticks on a phone change the power requested at each corner of an X-frame.

**Work in progress** · The simulator runs offline. The ESP32 sketch compiles, but the hardware hasn't been built or flight-tested. The sketch doesn't drive motors.

![Controller showing a right roll with the left motors at 67% and the right motors at 37%](docs/controller.png)

## Try it without hardware

[Download the project](https://github.com/THISUSERNAMEISSOODUMB/esp32-mini-drone/archive/refs/heads/main.zip), unzip it and open [index.html](index.html) in a browser. Tap **Run demo** for a 14-second walkthrough, or move the sticks yourself. No app or server is required.

| Control | On a phone | Keyboard |
| --- | --- | --- |
| Throttle | Left stick up or down | W / S |
| Yaw | Left stick sideways | A / D |
| Pitch | Right stick up or down | ↑ / ↓ |
| Roll | Right stick sideways | ← / → |
| Clear inputs | Reset | Space |

Try moving the left stick halfway up, then let go. The throttle stays at 50%. Push the right stick all the way to the right. The left motors rise to 70% and the right motors drop to 30%. That difference would roll the frame to the right.

## How the four values are calculated

The orange arrow marks the front. M1 through M4 run clockwise from the front left. The mixer adds or subtracts a correction for each axis, then limits each result to 0–100%.

| Motor | Position | Planned direction from above | Correction |
| --- | --- | --- | --- |
| M1 | Front left | Counterclockwise | + roll − pitch + yaw |
| M2 | Front right | Clockwise | − roll − pitch − yaw |
| M3 | Rear right | Counterclockwise | − roll + pitch + yaw |
| M4 | Rear left | Clockwise | + roll + pitch − yaw |

Each axis can change a motor command by up to 20 percentage points. Below 20% throttle this range shrinks, reaching zero when the throttle is off. The percentages show requested power. The simulator doesn't model lift, motor speed or flight dynamics.

## ESP32 bench test

The [Arduino sketch](firmware/MiniDrone/MiniDrone.ino) serves the same controller over local Wi-Fi. The phone sends stick positions and the ESP32 returns [four calculated values](firmware/MiniDrone/Mixer.h). With an MPU6050 connected, the display also shows three uncalibrated rotation rates in degrees per second. The gyro readings don't affect the mixer yet.

1. Install the **esp32 by Espressif Systems** board package in Arduino IDE. The compile check used version 3.3.13 and **ESP32 Dev Module**.
2. From the project folder run `python3 pack.py` to embed the page in the sketch. Repeat after editing the HTML.
3. Open `firmware/MiniDrone/MiniDrone.ino` in Arduino IDE. Start with only a USB-powered classic ESP32. No motors or propellers are needed.
4. Upload, open Serial Monitor at **115200 baud** and reset the board. Join **MiniDrone-Bench** on the phone with the password printed at startup. Open the local address shown there. The password changes on restart.

For the optional sensor test, power down before wiring. Use an MPU6050 breakout that supports 3.3 V power and 3.3 V I²C, with AD0 low for address `0x68`.

| MPU6050 breakout | Classic ESP32 |
| --- | --- |
| VCC | 3V3 |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| AD0 | GND |

## Checks and next steps

Run `python3 tests/check.py` with Node.js and g++ installed. It compares the browser and C++ mixers on 3,092 inputs and checks five invalid commands. The UI was also tested with simulated touch input and a mock sensor connection.

- [x] Dual-stick controller, guided demo and four motor indicators
- [x] ESP32 Wi-Fi sketch with optional gyro readout
- [ ] Verify the wireless link and sensor orientation on a real board
- [ ] Choose the frame, motors, matching drivers, propellers and battery together
- [ ] Add sensor calibration, stabilization, arming and signal-loss protection before any powered motor test

Keep motors off the ESP32 GPIO pins. Use suitable drivers and remove all propellers for bench tests.

[ESP-Drone hardware reference](https://docs.espressif.com/projects/espressif-esp-drone/en/latest/hardware.html) · [MPU6050 notes](https://docs.espressif.com/projects/espressif-esp-drone/en/latest/drivers.html) · [ESP32 Wi-Fi access point](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/wifi.html)
