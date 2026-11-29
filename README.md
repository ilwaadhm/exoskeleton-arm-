# Elbow Exoskeleton (Arduino Nano)

An elbow exoskeleton that helps you bend your arm. Turning a potentiometer (which stands in for muscle input) drives a 20 kg-cm servo, and the servo pulls a cable to assist the elbow. An I2C LCD shows the pot reading and the servo angle, and a switch puts the system into idle mode.

The build is based on the [Arduino Exoskeleton Arm](https://www.instructables.com/Arduino-Exoskeleton-Arm/) guide on Instructables.

![Wiring](docs/breadboard.svg)

## How it works

1. **Switch OFF:** the servo stays at 90° and the LCD shows `SWITCH OFF / System idle`.
2. **Switch ON:** the pot reading (A7) is mapped to a servo angle from 0 to 180°.
3. The LCD refreshes every 200 ms. Refreshing it on every loop made it flicker.
4. The raw pot values and servo angles are printed to the Serial Monitor at 9600 baud.

## Hardware

| Part | Notes |
|---|---|
| Arduino Nano | GIAOBOT Dreamer Nano V4.1 clone. It needs the **CH340 driver**, and you select "Arduino Nano" in the IDE |
| Servo, 20 kg-cm | The final build uses the 20 kg servo; a 9 g servo is fine for testing. Power the 20 kg servo straight from the supply |
| Potentiometer | Wiper goes to A7 |
| 16x2 LCD with I2C backpack | Address `0x27` (some boards use `0x3F`) |
| Toggle switch | Between D2 and GND |
| Bench power supply | 7 V / 4.5 A into VIN (see the wiring notes) |
| Breadboard and jumper wires | |

## Wiring

Full table, power rules and troubleshooting: **[docs/wiring.md](docs/wiring.md)**

| Arduino | Connects to |
|---|---|
| VIN | Supply +7 V |
| GND | Supply GND (shared with servo, LCD and pot) |
| 5V | LCD VCC, pot outer leg |
| D4 | Servo signal |
| D2 | Switch (other leg to GND) |
| A7 | Pot wiper |
| A4 / A5 | LCD SDA / SCL |

## Getting started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and the CH340 driver.
2. In the Library Manager, install **LiquidCrystal I2C** (by Frank de Brabander).
3. Open `exoskeleton/exoskeleton.ino`.
4. Select **Board: Arduino Nano**. If the upload fails, set **Processor** to *ATmega328P (Old Bootloader)*.
5. Upload the sketch.

### Calibrating the potentiometer

1. Open the Serial Monitor at **9600 baud**.
2. Turn the pot all the way in both directions and write down the lowest and highest `Raw:` values.
3. Put those values into `potMin` and `potMax` at the top of the sketch, then upload again.

## Project structure

```
elbow-exoskeleton/
├── exoskeleton/
│   └── exoskeleton.ino   # Arduino sketch
├── docs/
│   ├── wiring.md         # wiring table, power rules, troubleshooting
│   └── breadboard.svg    # wiring diagram
├── media/
│   ├── exoskeleton.jpg   # photo of the finished build
│   └── demo.mp4          # video of the exoskeleton in action
└── README.md
```

## Planned upgrades

- Replace the potentiometer with an **EMG sensor**, so the motor turns on when muscle activity goes above a threshold
- Add an **MPU6050 IMU** to measure the real arm angle
- Move the components to the side of the arm, and add a passive pulley and a shoulder strap
- Longer term: switch to a **MAB Robotics AK70-9** actuator (CAN-FD) controlled by a Raspberry Pi 4

## Author

Ilwaad Mahamed & Sabrina Lina Kmar
