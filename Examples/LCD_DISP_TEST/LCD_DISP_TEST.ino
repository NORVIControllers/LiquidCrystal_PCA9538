#include "LiquidCrystal_PCA9538.h"
#include <Wire.h>

// I2C address of PCA9538
#define PCA9538_ADDR 0x73

#define SCL 17
#define SDA 16

PCA9538_LCD lcd(PCA9538_ADDR);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(SDA,SCL);
  delay(1000);

  lcd.begin(16,4);

  lcd.setCursor(0,1);    // (Columns, Rows)
  lcd.print("Hello PCA9538_LCD");
  delay(1000);

  lcd.clear();

}

void loop() {

  lcd.setCursor(0,0);
  lcd.print("Hello");
  delay(2000);

  lcd.setCursor(6,0);
  lcd.print("ABCDEFGH");
  delay(2000);

  lcd.setCursor(5,1);
  lcd.print("ijklmno");
  delay(2000);

  lcd.setCursor(10,2);
  lcd.print("PQRST");
  delay(2000);

  lcd.setCursor(10,3);
  lcd.print("123456789");
  delay(2000);

  lcd.clear();

}
