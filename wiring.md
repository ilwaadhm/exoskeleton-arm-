# Wiring (koblingsskjema)

Power source: bench power supply (strømforsyning) set to **7 V, 4.5 A**.

![Breadboard wiring](breadboard.svg)

## Connection table

| Wire   | From                    | To                                      |
|--------|-------------------------|-----------------------------------------|
| Power  | Supply **+7 V**         | Arduino **VIN**                         |
| Power  | Supply **+7 V**         | Servo red (+)                           |
| Ground | Supply **GND**          | Arduino GND, servo brown/black, LCD GND, pot GND (all shared) |
| Logic  | Arduino **5V**          | LCD VCC, potentiometer outer leg        |
| Signal | Arduino **D4**          | Servo signal (yellow/orange)            |
| Signal | Arduino **A7**          | Potentiometer middle leg (wiper)        |
| Signal | Arduino **A4**          | LCD SDA                                 |
| Signal | Arduino **A5**          | LCD SCL                                 |
| Signal | Arduino **D2**          | Switch leg 1 (switch leg 2 to GND)      |

## Breadboard layout (text version)

```
 Bench supply 7V/4.5A
   (+) ──────────┬──────────────────────── + rail (7 V)
   (-) ──────┬───┼──────────────────────── - rail (GND)
             │   │
             │   ├── Nano VIN
             │   └── Servo red (+)
             │
             ├── Nano GND
             ├── Servo brown (-)
             ├── LCD GND
             ├── Pot leg 1
             └── Switch leg 2

 Nano 5V ──┬── LCD VCC
           └── Pot leg 3

 Nano D4 ───── Servo signal
 Nano A7 ───── Pot middle leg (wiper)
 Nano A4 ───── LCD SDA
 Nano A5 ───── LCD SCL
 Nano D2 ───── Switch leg 1
```

## Power rules that came out of testing

- **VIN needs 7–12 V.** At 5 V the Nano's onboard regulator can't work properly.
- **The 5V pin takes exactly 5 V.** It has no regulator. Never put 7 V on it.
- Choose one setup and don't mix them:
  - Supply at **5 V**, connected to the **5V pin**
  - Supply at **7 V**, connected to **VIN** (the current setup)
- **Feed the servo straight from the supply, never through the Nano.** A 20 kg servo can pull 2–3 A or more when it stalls.
- **All grounds must be connected together.** Without a shared ground the servo signal doesn't work.
- The LM2596 buck converter isn't used in this setup, so leave it disconnected.
- ⚠️ Most 20 kg servos are rated for **4.8–6.8 V**, so 7 V is a little high. A safer option is to set the LM2596 to about 6 V for the servo only, or to run the whole supply at 5 V on the 5V pin.

## Troubleshooting

| Symptom | Likely cause |
|---|---|
| Nothing powers on | The Nano has lost its own + wire to VIN |
| Power LED flickers | A loose wire, or the servo is browning out and resetting the board. Unplug the servo's + wire to test |
| LCD backlight is on but there's no text | Turn the contrast trim pot on the back of the I2C board |
| LCD shows nothing at all | Wrong I2C address. Run an I2C scanner, and try `0x3F` |
| Servo doesn't reach its full range | `potMin`/`potMax` aren't calibrated yet (see README) |
