#include <Wire.h>

// I2C address of the PCF8574 backpack (commonly 0x27 or 0x3F)
#define LCD_ADDR      0x27
#define LCD_BACKLIGHT 0x08
#define LCD_EN        0x04
#define LCD_RS        0x01

uint8_t blState = LCD_BACKLIGHT;

void i2cWriteByte(uint8_t data) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(data | blState);
  Wire.endTransmission();
}

void lcdPulseEnable(uint8_t data) {
  i2cWriteByte(data | LCD_EN);
  delayMicroseconds(1);
  i2cWriteByte(data & ~LCD_EN);
  delayMicroseconds(50);
}

void lcdWrite4Bits(uint8_t nibble) {
  i2cWriteByte(nibble);
  lcdPulseEnable(nibble);
}

void lcdSend(uint8_t value, uint8_t mode) {
  uint8_t highNib = value & 0xF0;
  uint8_t lowNib  = (value << 4) & 0xF0;
  lcdWrite4Bits(highNib | mode);
  lcdWrite4Bits(lowNib | mode);
}

void lcdCommand(uint8_t cmd) {
  lcdSend(cmd, 0);
}

void lcdWriteChar(char c) {
  lcdSend((uint8_t)c, LCD_RS);
}

void lcdPrint(const char* str) {
  while (*str) {
    lcdWriteChar(*str++);
  }
}

void lcdSetCursor(uint8_t col, uint8_t row) {
  const uint8_t rowOffsets[2] = {0x00, 0x40};
  if (row > 1) row = 1;
  lcdCommand(0x80 | (col + rowOffsets[row]));
}

void lcdClear() {
  lcdCommand(0x01);
  delay(2);
}

void lcdBacklight(bool on) {
  blState = on ? LCD_BACKLIGHT : 0x00;
  i2cWriteByte(0x00);
}

void lcdInit() {
  Wire.begin();
  delay(50);
  blState = LCD_BACKLIGHT;
  i2cWriteByte(0x00);
  delay(50);

  // HD44780 4-bit initialization sequence
  lcdWrite4Bits(0x30);
  delay(5);
  lcdWrite4Bits(0x30);
  delay(5);
  lcdWrite4Bits(0x30);
  delay(1);
  lcdWrite4Bits(0x20); // Switch to 4-bit mode
  delay(1);

  lcdCommand(0x28); // 2 lines, 5x8 font
  lcdCommand(0x0C); // Display ON, cursor OFF
  lcdCommand(0x06); // Left-to-right entry mode
  lcdClear();
}

void setup() {
  Serial.begin(9600);
  lcdInit();

  // Startup backlight check (blinks twice)
  for (int i = 0; i < 2; i++) {
    lcdBacklight(false);
    delay(200);
    lcdBacklight(true);
    delay(200);
  }

  lcdSetCursor(0, 0);
  lcdPrint("1.5V Pil Olcer  ");
  lcdSetCursor(0, 1);
  lcdPrint("Hazir! (0x27)   ");
  Serial.println("PIL_OLCER_HAZIR");
  delay(1500);
  lcdClear();
}

void loop() {
  // Floating-pin / battery presence detection:
  // Briefly enable the internal pull-up (~30k ohm). If no battery is connected,
  // A0 rises near 5V (>600). If a 1.5V battery is connected, its low internal
  // resistance holds A0 at the battery's voltage (<600).
  pinMode(A0, INPUT_PULLUP);
  delay(2);
  analogRead(A0); // Dummy read for ADC settling
  int pullupReading = analogRead(A0);
  pinMode(A0, INPUT); // Disable pull-up before measurement

  if (pullupReading > 600) {
    // No battery connected: show idle prompt instead of floating noise
    lcdSetCursor(0, 0);
    lcdPrint("1.5V Pil Olcer  ");
    lcdSetCursor(0, 1);
    lcdPrint("Pil Degdiriniz..");
    Serial.println("PIL_YOK");
    delay(300);
    return;
  }

  // Battery detected: measure true voltage using a 20-sample average
  delay(5);
  analogRead(A0); // Dummy read for ADC settling
  long sum = 0;
  const int sampleCount = 20;
  for (int i = 0; i < sampleCount; i++) {
    sum += analogRead(A0);
    delay(5);
  }
  float avgRaw = sum / (float)sampleCount;
  float voltage = avgRaw * (5.0 / 1023.0);

  char voltStr[8];
  dtostrf(voltage, 4, 2, voltStr);

  lcdSetCursor(0, 0);
  lcdPrint("Voltaj: ");
  lcdPrint(voltStr);
  lcdPrint(" V   ");

  lcdSetCursor(0, 1);
  if (voltage > 1.75) {
    lcdPrint("Durum: >1.5V!   ");
  } else if (voltage >= 1.45) {
    lcdPrint("Durum: DOLU     ");
  } else if (voltage >= 1.25) {
    lcdPrint("Durum: IYI      ");
  } else if (voltage >= 1.05) {
    lcdPrint("Durum: ZAYIF    ");
  } else {
    lcdPrint("Durum: BITIK    ");
  }

  Serial.print("Voltaj: ");
  Serial.print(voltStr);
  Serial.println(" V");

  delay(300);
}
