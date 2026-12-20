# Battery Tester 

A lightweight, zero-dependency **1.5V AA/AAA battery voltage tester** built with an **Arduino Uno** and a **16x2 LCD with a 4-pin PCF8574 I2C backpack**.

No external resistors, battery holder, or third-party LCD libraries are required—just touch the battery terminals with jumper wires to read the voltage and charge status instantly.

## Features

- **Zero External Libraries:** Drives the HD44780 16x2 LCD over I2C directly using Arduino's built-in `Wire.h`, avoiding version conflicts between different `LiquidCrystal_I2C` libraries.
- **Automatic Battery Presence Detection (No Floating Noise):** Uses Arduino's internal pull-up resistor briefly before each reading to detect whether a battery is actually connected. When idle, the screen stays clean (`Pil Degdiriniz..`) instead of displaying random floating voltages.
- **Stable Readings:** Averages 20 consecutive ADC samples on `A0` for smooth, jitter-free voltage measurements.
- **Clear Battery Health Classification:** Displays both exact voltage (`0.00 V`) and a human-readable status (`DOLU`, `IYI`, `ZAYIF`, `BITIK`).
- **Serial Monitor Logging:** Mirrors status and voltage readings over Serial at `9600` baud.

## Hardware Requirements

- 1x Arduino Uno (or compatible ATmega328P board)
- 1x 16x2 LCD Display with 4-pin I2C (PCF8574) module
- Jumper wires (male-to-female / male-to-male)

## Wiring

### I2C 16x2 LCD → Arduino Uno

| LCD Pin | Arduino Uno Pin |
| ------- | --------------- |
| `GND`   | `GND`           |
| `VCC`   | `5V`            |
| `SDA`   | `A4`            |
| `SCL`   | `A5`            |

### 1.5V Battery Probes → Arduino Uno

| Battery Terminal | Arduino Uno Pin |
| ---------------- | --------------- |
| Positive (`+`)   | `A0`            |
| Negative (`-`)   | `GND`           |

> **Safety Note:** Only test cells up to **5V** (designed for 1.5V AA/AAA batteries). Always respect polarity—do not apply negative voltage to `A0`.

## How It Works

1. **Idle / Presence Check:** Before taking a measurement, `A0` is briefly switched to `INPUT_PULLUP` (~30 kΩ internal resistor to 5V) for 2 ms.
   - If **no battery is connected**, the open pin is pulled up near 5V (`analogRead > 600`), so the LCD displays the idle message.
   - If a **1.5V battery is connected**, its low internal resistance easily overpowers the weak pull-up and holds `A0` at the battery's voltage (`analogRead < 600`).
2. **Voltage Measurement:** `A0` is switched back to `INPUT` (high impedance), 20 samples are averaged, and the voltage is computed as:

   $$V = \text{avgRaw} \times \frac{5.0}{1023.0}$$

## Battery Status Thresholds

| Measured Voltage | LCD Status | Meaning |
| ---------------- | ---------- | ------- |
| `> 1.75 V`       | `>1.5V!`   | Above standard 1.5V cell range |
| `1.45 V – 1.75 V`| `DOLU`     | Full / fresh battery |
| `1.25 V – 1.44 V`| `IYI`      | Good / usable |
| `1.05 V – 1.24 V`| `ZAYIF`    | Weak / low charge |
| `< 1.05 V`       | `BITIK`    | Depleted / dead |

## Getting Started

### Using Arduino IDE
1. Open `pil_olcer/pil_olcer.ino` in the Arduino IDE.
2. Select **Board:** `Arduino Uno` and your connected **Port**.
3. Click **Upload**.

### Using `arduino-cli`
```bash
arduino-cli compile --fqbn arduino:avr:uno pil_olcer
arduino-cli upload -p /dev/cu.usbserial-XXXX --fqbn arduino:avr:uno pil_olcer
```

## Troubleshooting

- **Backlight is on, but no text appears:** Slowly turn the **blue contrast potentiometer** on the back of the I2C module with a small screwdriver until characters become crisp.
- **Backlight does not turn on:** Verify that the 2-pin `LED` jumper on the back of the I2C module is installed and check your `5V`/`GND` jumper wires.
- **Screen does not respond at all:** Some PCF8574A modules use I2C address `0x3F` instead of `0x27`. Update `#define LCD_ADDR 0x27` at the top of `pil_olcer.ino` accordingly.

