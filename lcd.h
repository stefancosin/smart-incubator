#ifndef LCD_DISPLAY_H
#define LCD_DISPLAY_H

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

void lcdInit();
void lcdClear();
void lcdInitWrite();
void lcdSensorFaulttWrite();
void lcdTemperatureWrite(float temperature);
void lcdHumidityWrite(float humidity);

#endif
