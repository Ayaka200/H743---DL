//
// 240x240 RGB565 image, high byte first
//
#ifndef H743_LED_INT_LCD_IMG_H
#define H743_LED_INT_LCD_IMG_H

#include "main.h"

#define INT_LCD_IMG_WIDTH   240
#define INT_LCD_IMG_HEIGHT  240
#define INT_LCD_IMG_SIZE    (INT_LCD_IMG_WIDTH * INT_LCD_IMG_HEIGHT * 2u)

extern const uint8_t Int_LCD_Image[INT_LCD_IMG_SIZE];

#endif //H743_LED_INT_LCD_IMG_H
