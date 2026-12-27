# Dual Reaction-Wheel Self-Balancing Unicycle Robot

My final-year project at Uva Wellassa University. A self-balancing unicycle robot that stands on one ground wheel and uses two spinning reaction wheels to keep itself upright. It carries a small payload (the original target was 500 g) and every control value can be tuned from a phone over the robot's own WiFi page.

This is the firmware and the working record of the robot as I built it.

![The robot on the bench](photos/robot-bench.jpg)

## Demo

- `media/robot-demo.mp4` - the robot balancing on a table during a test run.
- `photos/` - the finished robot on the bench, side view and angled view, plus screenshots of the phone tuning page.

| Side view | Phone tuning page |
| --- | --- |
| ![Side view](photos/robot-side-view.jpg) | ![Tuning page](photos/tuning-page-1.jpg) |

## How it works

The ESP32 runs one control loop at 250 Hz (every 4 ms):

1. **Sensor.** An MPU6050 is read over I2C. At start-up the gyro offset is measured while the robot is held still, and small gyro noise is zeroed.
2. **Filter.** A complementary filter (98% gyro, 2% accelerometer) turns the raw readings into one steady tilt angle. Upright is zero, calibrated at start.
3. **Balance with the reaction wheels.** A PD controller (Kp 1400, Kd 55) turns the tilt error and gyro rate into a step frequency for the two NEMA17 steppers. There is no integral term on this loop: the reaction wheels react fast, and an integral made them hunt. A small extra term lowers the demand when a wheel is already spinning fast. Past 20 degrees of tilt the robot counts it as a fall and stops.
4. **Ground wheel.** A Nidec 24H brushless wheel runs a full PID loop (Kp 65, Ki 12, Kd 2.5) that starts at 0.8 degrees of tilt and drives the robot back under its own centre of gravity. The integral is limited and the speed is ramped. A manual forward/back slider on the web page takes over from the PID when I want to drive it by hand.
5. **Reaction bias.** A "Reaction Bias" setting adds a fixed push (a percentage of maximum wheel speed) to the controller output instead of reversing the wheels around upright. The wheels keep spinning in one direction and the controller modulates around that speed. This is what removed the twitching I had when the wheels had to reverse through zero.
6. **Tuning page.** The ESP32 starts its own WiFi network and serves a page for a phone: start/stop balancing, emergency stop, PID gains, base and maximum wheel frequency, spin-up and reversal ramps, bias, ground-wheel engage angle, buzzer pin and low-battery threshold, and the battery ADC correction factor. Values are saved in ESP32 flash (Preferences), so they survive a restart and a new upload.
7. **Display and battery.** A 128x64 SSD1306 OLED shows the start-up splash, then state (STANDBY / BALANCING), tilt angle, gyro rate, reaction wheel RPM and battery voltage, plus a thumbs-up when balancing starts. The display is sent in small chunks between control steps so it does not slow the loop. Battery voltage comes from a 100 k / 27 k divider on GPIO34; the code takes the median of 32 samples and smooths it.
8. **Buzzer and safety.** A buzzer beeps at start-up, alarms fast on a fall or emergency stop, and warns when the battery is low (7.7 V by default). An emergency stop input and the fall checks cut both the reaction wheels and the ground wheel.

## Hardware

| Part | What it does |
| --- | --- |
| ESP32 (DOIT ESP32 DevKit V1, 30-pin) | Runs the loop, WiFi page, display |
| MPU6050 | Tilt angle and gyro rate over I2C |
| SSD1306 128x64 OLED | Status display over I2C |
| 2 x NEMA17 stepper + 2 x DRV8825 | Reaction wheels |
| Nidec 24H055M020 brushless | Ground wheel (built-in driver) |
| S-60-12 power supply (220 V AC to 12 V DC, 5 A) | Motors |
| 2S battery pack + XL4005 buck | 5 V for the ESP32 |
| Buzzer, LED, push button | Alerts and emergency stop |

Microstepping is set in hardware at 1/16 (the DRV8825 M0-M2 pins are not wired to the ESP32). The firmware changes the step pulse frequency, not the microstep mode. That gives 1600 steps per revolution.

## Wiring (as in the firmware)

| Signal | ESP32 pin |
| --- | --- |
| I2C SDA / SCL (MPU6050 + OLED) | 21 / 22 |
| Reaction wheel 1 STEP / DIR / EN | 13 / 14 / 27 |
| Reaction wheel 2 STEP / DIR / EN | 33 / 18 / 19 |
| Nidec yellow (speed) | 32 |
| Nidec green (direction) | 25 |
| Nidec blue (start/stop) | 26 |
| Emergency stop button | 23 |
| Battery voltage divider | 34 |
| Buzzer | 4 by default (settable on the page: 2, 4, 5, 15, 16 or 17) |

The Nidec speed pin is driven as a frequency, not as a PWM duty, because the built-in driver in the 24H expects a pulse train. The OLED and the MPU6050 share the same I2C bus at 0x3C and 0x68.

## Flashing

1. Open `firmware/unicycle_robot_firmware.ino` in the Arduino IDE with ESP32 board support installed.
2. Install the libraries: `Adafruit MPU6050`, `Adafruit Unified Sensor`, `Adafruit GFX Library`, `Adafruit SSD1306`.
3. Set the WiFi name and password near the top of the file (`AP_SSID`, `AP_PASSWORD`). They are placeholders in this copy.
4. Select the DOIT ESP32 DEVKIT V1 board and upload.
5. Join the robot's WiFi from a phone and open the page at the robot's address. Press start to balance; the emergency stop is always on screen.

Hold the robot still for the first couple of seconds after power on: that is when the gyro offset and the upright reference are measured.

## Results and status

- The robot balances with a 100 g load on top, and stays up for a few seconds at a time hands-free on a bench.
- At the 500 g target it is not stable, which was the honest result written in the final report.
- It balances on one axis only (tilt forward and back). Side-to-side is not controlled.
- The reaction wheels stay cool at full speed for half an hour on the DRV8825 drivers, which was my main worry before the tests.

## What I learned

- A reaction wheel robot wants a fast PD loop, not a slow PID one. Every bit of integral I added on the reaction wheels showed up as a slow hunting motion.
- Reversing a spinning wheel through zero costs more than it looks. Keeping the wheels spinning and modulating around a bias speed made the balance much calmer.
- The ground wheel and the reaction wheels want different things: the Nidec is happy at low speed and low frequency but does not like fast direction reversals, which is exactly what the reaction wheels have to do. That is why the ground wheel runs the slow PID recovery and the steppers do the fast balancing.
- Tuning from the phone, with the values saved across reboots, turned every gain change from a re-flash into a slider.

## Repo layout

```
firmware/unicycle_robot_firmware.ino   ESP32 sketch (no comments, by design)
media/robot-demo.mp4                   demo video
photos/                                robot photos and phone tuning page screenshots
```
