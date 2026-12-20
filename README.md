# 1.5V Battery Tester (Arduino Uno)

Simple 1.5V AA/AAA battery voltage tester using an Arduino Uno and a 16x2 I2C LCD. No external LCD libraries or resistors needed; it drives the LCD directly over `Wire.h` and reads the battery straight from `A0`.

## Demo

Comparison with a digital multimeter (1.607 V vs 1.59-1.60 V on the Arduino):

<BURAYA_GITHUB_VIDEO_LINKI>

## Parts

- Arduino Uno
- 16x2 LCD with PCF8574 I2C module
- Jumper wires

## Wiring

| LCD (I2C) | Arduino Uno |
| --------- | ----------- |
| GND       | GND         |
| VCC       | 5V          |
| SDA       | A4          |
| SCL       | A5          |

Connect the battery `+` to `A0` and `-` to `GND` using jumper wires. Only test cells up to 5V and watch the polarity.

## How It Works

Before reading the voltage, `A0` is briefly set to `INPUT_PULLUP` for 2 ms. If nothing is connected, the pin gets pulled up near 5V so the screen stays on `Pil Degdiriniz..` instead of showing random floating numbers. When a battery is touched to the wires, it pulls the pin down to its actual voltage, and the code averages 20 ADC samples for a steady reading.

Readings are also printed to the Serial Monitor at `9600` baud.

## Voltage Levels

| Voltage       | Status   |
| ------------- | -------- |
| > 1.75 V      | `>1.5V!` |
| 1.45 - 1.75 V | `DOLU`   |
| 1.25 - 1.44 V | `IYI`    |
| 1.05 - 1.24 V | `ZAYIF`  |
| < 1.05 V      | `BITIK`  |

## Usage

Open `BatteryTester.ino` in the Arduino IDE and upload it to an Arduino Uno.

- If the screen lights up with no text, adjust the contrast pot on the back of the I2C module.
- If the LCD doesn't respond at all, try changing `#define LCD_ADDR 0x27` to `0x3F`.
