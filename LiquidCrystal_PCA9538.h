#ifndef LIQUIDCRYSTAL_PCA9538_H
#define LIQUIDCRYSTAL_PCA9538_H

#include <Arduino.h>

// PCA9538 register addresses
#define PCA9538_INPUT_REG 0x00
#define PCA9538_OUTPUT_REG 0x01
#define PCA9538_POLARITY_REG 0x02
#define PCA9538_CONFIG_REG 0x03

// GPIO pins
#define GPIO1 0x01
#define GPIO2 0x02
#define GPIO3 0x04
#define GPIO4 0x08
#define GPIO5 0x10
#define GPIO6 0x20
#define GPIO7 0x40
#define GPIO8 0x80

// commands
#define LCD_CLEARDISPLAY 0x01
#define LCD_RETURNHOME 0x02
#define LCD_ENTRYMODESET 0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_CURSORSHIFT 0x10
#define LCD_FUNCTIONSET 0x20
#define LCD_SETCGRAMADDR 0x40
#define LCD_SETDDRAMADDR 0x80

// flags for display entry mode
#define LCD_ENTRYRIGHT 0x00
#define LCD_ENTRYLEFT 0x02
#define LCD_ENTRYSHIFTINCREMENT 0x01
#define LCD_ENTRYSHIFTDECREMENT 0x00

// flags for display on/off control
#define LCD_DISPLAYON 0x04
#define LCD_DISPLAYOFF 0x00
#define LCD_CURSORON 0x02
#define LCD_CURSOROFF 0x00
#define LCD_BLINKON 0x01
#define LCD_BLINKOFF 0x00

// flags for display/cursor shift
#define LCD_DISPLAYMOVE 0x08
#define LCD_CURSORMOVE 0x00
#define LCD_MOVERIGHT 0x04
#define LCD_MOVELEFT 0x00

// flags for function set
#define LCD_8BITMODE 0x10
#define LCD_4BITMODE 0x00
#define LCD_2LINE 0x08
#define LCD_1LINE 0x00
#define LCD_5x10DOTS 0x04
#define LCD_5x8DOTS 0x00

class PCA9538_LCD {
  public:
    PCA9538_LCD(uint8_t address, uint8_t rs=1, uint8_t rw=2, uint8_t en=3, uint8_t bk=4, uint8_t d4=5, uint8_t d5=6, uint8_t d6=7, uint8_t d7=8);
    void pinMode(uint8_t pin, uint8_t mode);
    void digitalWrite(uint8_t pin, uint8_t value);
    void begin(uint8_t cols, uint8_t rows);
    void setRowOffsets(int row0, int row1, int row2, int row3);
    void clear();
    void print(const String &text);
    void display();
    void setCursor(uint8_t col, uint8_t row);
    void command(uint8_t cmd);
    void write(uint8_t value);
    void bk_on();
    void bk_off();

  private:
    uint8_t _rs_pin; // LOW: command. HIGH: character.
    uint8_t _rw_pin; // LOW: write to LCD. HIGH: read from LCD.
    uint8_t _enable_pin; // activated by a HIGH pulse.
    uint8_t _backlight;
    uint8_t _data_pins[8];
    uint8_t _cols, _rows;
  
    uint8_t _displayfunction;
    uint8_t _displaycontrol;
    uint8_t _displaymode;
  
    uint8_t _initialized;
  
    uint8_t _numlines;
    uint8_t _row_offsets[4];

    uint8_t _address; 
    
    uint8_t readRegister(uint8_t reg);
    void writeRegister(uint8_t reg, uint8_t value); 
    uint8_t portMap(uint8_t pin);

    void send(uint8_t value, uint8_t mode);
    void write4bits(uint8_t value);
    void pulseEnable();

    
};

#endif
