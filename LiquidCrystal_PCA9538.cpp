#include "LiquidCrystal_PCA9538.h"
#include "Wire.h"

PCA9538_LCD::PCA9538_LCD(uint8_t address, uint8_t rs, uint8_t rw, uint8_t en, uint8_t bk,
                         uint8_t d4, uint8_t d5, uint8_t d6, uint8_t d7){
    _address         = address;        // save the address id
    _rs_pin = rs;
    _rw_pin = rw;
    _enable_pin = en;
    _backlight = bk;
    _data_pins[0] = d4;
    _data_pins[1] = d5;
    _data_pins[2] = d6;
    _data_pins[3] = d7;
}

void PCA9538_LCD::pinMode(uint8_t pin, uint8_t mode) {
  uint8_t config = readRegister(PCA9538_CONFIG_REG);
  uint8_t port;

  port = portMap(pin);
  if (port == 255) Serial.println("Invalid pin number!!!");  // Invalid pin
  
  if (mode == INPUT) {
    config |= port;
  } else {
    config &= ~port;
  }
  writeRegister(PCA9538_CONFIG_REG, config);
}


void PCA9538_LCD::digitalWrite(uint8_t pin, uint8_t value) {
  uint8_t output = readRegister(PCA9538_OUTPUT_REG);
  uint8_t port;

  port = portMap(pin);
  if (port == 255) Serial.println("Invalid output pin number!!!");  // Invalid pin
  
  if (value == LOW) {
    output &= ~port;
  } else {
    output |= port;
  }
  writeRegister(PCA9538_OUTPUT_REG, output);
}


uint8_t PCA9538_LCD::readRegister(uint8_t reg) {
  Wire.beginTransmission(_address);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(_address, 1);
  return Wire.read();
}


void PCA9538_LCD::writeRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(_address);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

uint8_t PCA9538_LCD::portMap(uint8_t pin) {
  switch (pin) {
    case 1: return 0x01;
    case 2: return 0x02;
    case 3: return 0x04;
    case 4: return 0x08;
    case 5: return 0x10;
    case 6: return 0x20;
    case 7: return 0x40;
    case 8: return 0x80;
    default:
      Serial.println("Invalid pin no!!! (Expected value 1-8)");
      return 255;   
  }
}

void PCA9538_LCD::begin(uint8_t cols, uint8_t rows) {
    _cols = cols;
    _rows = rows;

    if (_rows > 1) {
      _displayfunction |= LCD_2LINE;
    }
    _numlines = _rows;

    _displayfunction |= LCD_5x10DOTS;

    pinMode(_rs_pin, OUTPUT);
    pinMode(_rw_pin, OUTPUT);
    pinMode(_enable_pin, OUTPUT);
    pinMode(_backlight, OUTPUT);
    for (int i = 0; i < 4; i++) {
        pinMode(_data_pins[i], OUTPUT);
    }

    delay(50);

    digitalWrite(_backlight, HIGH);  // Initially turn on the Backlight

    // Now we pull both RS and R/W low to begin commands
    digitalWrite(_rs_pin, LOW);
    digitalWrite(_enable_pin, LOW);
    digitalWrite(_rw_pin, LOW);
    
    write4bits(0x03);
    delayMicroseconds(4500);
    write4bits(0x03);
    delayMicroseconds(4500);
    write4bits(0x03);
    delayMicroseconds(150);
    write4bits(0x02);  // Set to 4-bit mode

    // finally, set # lines, font size, etc.
    command(LCD_FUNCTIONSET | _displayfunction);

    // turn the display on with no cursor or blinking default
    _displaycontrol = LCD_DISPLAYON | LCD_CURSOROFF | LCD_BLINKOFF;  
    display();
      
    clear();
    
    // Initialize to default text direction (for romance languages)
    _displaymode = LCD_ENTRYLEFT | LCD_ENTRYSHIFTDECREMENT;
    // set the entry mode
    command(LCD_ENTRYMODESET | _displaymode);
}



void PCA9538_LCD::clear()
{
  command(LCD_CLEARDISPLAY);  // clear display, set cursor position to zero
  delayMicroseconds(2000);  // this command takes a long time!
}

void PCA9538_LCD::print(const String &text) {
    for (char c : text) {
        write(c);
    }
}


void PCA9538_LCD::display() {
  _displaycontrol |= LCD_DISPLAYON;
  command(LCD_DISPLAYCONTROL | _displaycontrol);
}

void PCA9538_LCD::setCursor(uint8_t col, uint8_t row) {

    int row_offsets[] = { 0x00, 0x40, 0x14, 0x54 };
    if ( row > _numlines ) {
      row = _numlines-1;    // we count rows starting w/0
    }
    
    command(LCD_SETDDRAMADDR | (col + row_offsets[row]));
}


void PCA9538_LCD::command(uint8_t cmd) {
    send(cmd, LOW);
}

void PCA9538_LCD::write(uint8_t value) {
    send(value, HIGH);
}

void PCA9538_LCD::send(uint8_t value, uint8_t mode) {
    digitalWrite(_rs_pin, mode);
    digitalWrite(_rw_pin, LOW);
    
    write4bits(value >> 4);
    write4bits(value);
}

void PCA9538_LCD::pulseEnable() {
    digitalWrite(_enable_pin, LOW);
    delayMicroseconds(1);
    digitalWrite(_enable_pin, HIGH);
    delayMicroseconds(1);
    digitalWrite(_enable_pin, LOW);
    delayMicroseconds(100);
}

void PCA9538_LCD::write4bits(uint8_t value) {
    for (int i = 0; i < 4; i++) {
        uint8_t pin = _data_pins[i];
        digitalWrite(pin, (value >> i) & 0x01);
    }
    pulseEnable();
}


void PCA9538_LCD::bk_on(){
  digitalWrite(_backlight, HIGH);  // Initially turn on the Backlight
}

void PCA9538_LCD::bk_off(){
  digitalWrite(_backlight, LOW);  // Initially turn on the Backlight
}
