# ACE Liner X4

A line-following robot of the ACE lineup. Also known as ACE Liner II. It reads four digital IR sensors, computes a weighted position error, and steers with a filtered PD controller that slows down in curves so turns glide instead of swerve.

## Hardware

| Part | Notes |
|---|---|
| Arduino Nano (ATmega328P) | Mounted on the expansion board |
| 4x digital IR line sensors | TCRT5000-style modules with an onboard pot |
| 2x DC gear motors | Up to 1.2 A continuous per channel |
| Battery | 6-12 V, connected to the VIN screw terminal |

## Pin map

The driver is wired to the Nano on the board itself. **Do not jumper STBY, PWMA, or PWMB to 5V**, and do not put sensors on D5, D6, or D12.

| Function | Nano pin | Driver pin |
|---|---|---|
| Left motor | D9 | AIN1 |
| Left motor | D10 | AIN2 |
| Right motor | D11 | BIN1 |
| Right motor | D3 | BIN2 |
| Left enable (PWMA) | D6 | PWMA |
| Right enable (PWMB) | D5 | PWMB |
| Standby | D12 | STBY |

| Sensor (left to right) | Nano pin |
|---|---|
| S1 | D2 |
| S2 | D4 |
| S3 | D7 |
| S4 | D8 |

The sketch drives PWMA, PWMB, and STBY HIGH in `setup()`. Speed control is done by PWM on the AIN/BIN pins.

## How it works

1. **Position error.** Each sensor has a weight: `-3, -1, +1, +3`. The error is the average weight of the sensors currently on the line. Negative means the line is left, positive means right.
2. **Smoothing.** Digital sensors make the error jump in steps, so it is low-pass filtered (`alpha`) and sampled on a fixed 5 ms tick.
3. **PD control.** `correction = Kp * error + Kd * (error - lastError)`. The correction is added to one wheel and subtracted from the other.
4. **Curve slowdown.** Base speed drops in proportion to the error (`slowK`), so tight curves are taken slower.
5. **Line lost.** If no sensor sees the line, the robot spins toward the side where it last saw it.

## Setup

1. Mount the Nano on the expansion board and connect the motors to the driver outputs.
2. Plug each sensor into its header (D2, D4, D7, D8). **Check the module's pin order against the header** (GND, 5V, signal) before powering on. Reversed power destroys these modules.
3. Connect the battery to the VIN screw terminal. Use only one power source at a time (battery or 5V input, not both).
4. In the Arduino IDE, select **Arduino Nano**, the right COM port, and **ATmega328P (Old Bootloader)** if the upload fails with `not in sync`.
5. Upload `line_follower.ino`.

## Sensor calibration

Run a quick serial check before the first drive:

```cpp
const int S1 = 2, S2 = 4, S3 = 7, S4 = 8;

void setup() {
  Serial.begin(9600);
  pinMode(S1, INPUT); pinMode(S2, INPUT);
  pinMode(S3, INPUT); pinMode(S4, INPUT);
}

void loop() {
  Serial.print(digitalRead(S1)); Serial.print("  ");
  Serial.print(digitalRead(S2)); Serial.print("  ");
  Serial.print(digitalRead(S3)); Serial.print("  ");
  Serial.println(digitalRead(S4));
  delay(100);
}
```

- Hold the sensors 3 to 10 mm above the surface, at their running height.
- Turn each module's pot until its LED switches between the line and the floor.
- In this build, **black line reads 0 and white floor reads 1**, so `LINE_IS_HIGH = false`. Flip it if yours are the other way.
- Avoid bright ambient light. Sunlight and phone flashlights can saturate IR sensors.

## Tuning

| Parameter | Default | What it does |
|---|---|---|
| `baseSpeed` | 90 | Straight-line speed (0-255) |
| `Kp` | 16 | Tracking strength |
| `Kd` | 40 | Damping, reduces wobble |
| `slowK` | 12 | Speed removed per unit of error |
| `alpha` | 0.5 | Error smoothing (1 = none, lower = smoother) |
| `minSpeed` | 0 | Raise to about 40 if a wheel stalls at low PWM |
| `searchSpeed` | 80 | Spin speed when the line is lost |

Tune in this order:

1. Set `Kd = 0`, raise `Kp` until it follows the line with a slight wobble.
2. Raise `Kd` to damp the wobble.
3. Raise `slowK` if it overshoots curves, lower it if it crawls.
4. Raise `baseSpeed` in steps of 10, then retune `Kp` and `Kd`.

## Repository layout

```
line_follower.ino   main sketch
README.md           this file
```

## Credits

Board documentation and schematic: [Microbot Philippines](https://facebook.com/microbot.ph).
