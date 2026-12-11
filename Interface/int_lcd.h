//
// Created by 23029 on 2026/12/1.
// ST7789 240x240 SPI 彩色屏驱动（仿照 OLED.h 风格）
// 注：本屏只接 5 根线（SCK/MOSI/CS/DC/BL），无 RES/MISO：
//     - 复位使用 0x01 SWRESET 软复位
//     - 不支持回读（无 GetPoint / 读显存）
//

#ifndef __INT_LCD_H
#define __INT_LCD_H

#include "main.h"
extern uint16_t lcd_fb[];
/* ============================ 屏幕参数 ============================ */

#define LCD_WIDTH           240
#define LCD_HEIGHT          240
#define ROWS_PRE_CHUNK      32          // 拷贝次数

/* 字库字号（参数 Size 用这两个值） */
#define LCD_FONT_6x8        6
#define LCD_FONT_8x16       8

/* ============================ RGB565 常用颜色 ============================ */

#define LCD_WHITE           0xFFFF
#define LCD_BLACK           0x0000
#define LCD_BLUE            0x001F
#define LCD_RED             0xF800
#define LCD_GREEN           0x07E0
#define LCD_YELLOW          0xFFE0
#define LCD_CYAN            0x07FF
#define LCD_MAGENTA         0xF81F
#define LCD_GRAY            0x8410
#define LCD_ORANGE          0xFD20

/* ============================ 绘图填充标志 ============================ */

#define LCD_UNFILLED        0
#define LCD_FILLED          1

/* ============================ 底层写屏 ============================ */

void Int_LCD_WriteCmd(uint8_t Command);
void Int_LCD_WriteData(uint8_t Data);
void Int_LCD_WriteDataBuf(const uint8_t *buf, uint32_t len);
void Int_LCD_SendData_DMA(const uint8_t *buf, uint32_t len);

/* ============================ 初始化与控制 ============================ */

void Int_LCD_Init(uint8_t INVMode,uint8_t BLMode);
void Int_LCD_SetCursor(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void Int_LCD_Clear(void);
void Int_LCD_ClearArea(uint16_t x, uint16_t y, uint16_t Width, uint16_t Height);
void Int_LCD_Fill(uint16_t Color);
void Int_LCD_FillRect(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t Color);

/* ============================ 图像与字符 ============================ */

void Int_LCD_ShowImage(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t *Image, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowImage16(uint16_t x, uint16_t y, uint16_t width, uint16_t height, const uint8_t *Image);
void Int_LCD_ShowChar(uint16_t x, uint16_t y, char Char, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowString(uint16_t x, uint16_t y, char *string, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowNum(uint16_t x, uint16_t y, uint32_t Num, uint8_t Length, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowSignedNum(uint16_t x, uint16_t y, int32_t Num, uint8_t Length, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowHexNum(uint16_t x, uint16_t y, uint32_t Num, uint8_t Length, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowBinNum(uint16_t x, uint16_t y, uint32_t Num, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowFloatNum(uint16_t x, uint16_t y, double Number, uint8_t IntLength, uint8_t FraLength, uint8_t Size, uint16_t Color, uint16_t BackColor);
void Int_LCD_ShowChinese(uint16_t x, uint16_t y, char *Chinese, uint16_t Color, uint16_t BackColor);
void Int_LCD_Printf(int16_t X, int16_t Y, uint8_t Size, uint16_t Color, uint16_t BackColor, char *format, ...);

/* 刷新缓存：把帧缓冲（lcd_fb）的脏区域刷到屏幕（绘图后必须调用） */
void Int_LCD_Updata(void);

/* ============================ 绘图 ============================ */

void Int_LCD_DrawPoint(int16_t x, int16_t y, uint16_t Color);
void Int_LCD_DrawLine(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1, uint16_t Color);
void Int_LCD_DrawRectangle(int16_t X, int16_t Y, uint16_t Width, uint16_t Height, uint8_t IsFilled, uint16_t Color);
void Int_LCD_DrawTriangle(int16_t X0, int16_t Y0, int16_t X1, int16_t Y1, int16_t X2, int16_t Y2, uint8_t IsFilled, uint16_t Color);
void Int_LCD_DrawCircle(int16_t X, int16_t Y, uint16_t Radius, uint8_t IsFilled, uint16_t Color);
void Int_LCD_DrawEllipse(int16_t X, int16_t Y, uint16_t A, uint16_t B, uint8_t IsFilled, uint16_t Color);
void Int_LCD_DrawArc(int16_t X, int16_t Y, uint16_t Radius, int16_t StartAngle, int16_t EndAngle, uint8_t IsFilled, uint16_t Color);
/* ============================================================== */
void Int_LCD_SetRotation(int16_t Rotation);
#endif // __INT_LCD_H
