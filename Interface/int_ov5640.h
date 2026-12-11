//
// Created by 23029 on 2026/12/7.
//

#ifndef H743_LED_INT_OV5640_H
#define H743_LED_INT_OV5640_H

#include "stm32h7xx_hal.h"
#include "int_lcd.h"

/* I2C4 上的 SCCB 地址（HAL 用 8 位格式） */
#define OV5640_I2C_ADDR      0x78

/* 芯片 ID 寄存器 */
#define OV5640_REG_CHIPID_H  0x300A
#define OV5640_REG_CHIPID_L  0x300B

/* sensor 实际输出尺寸（参考例程 OV5640_Width/Height） */
#define OV5640_SENSOR_W      400
#define OV5640_SENSOR_H      300

uint8_t  OV5640_WriteReg(uint16_t addr, uint8_t val);
uint8_t  OV5640_ReadReg(uint16_t addr);
uint16_t OV5640_ReadID(void);

uint32_t OV5640_Init(void);        /* 返回写入失败的条数，0 = 全部成功 */
void     OV5640_Set_Framesize(uint16_t width, uint16_t height); /* 设置输出尺寸（400x300） */
void     OV5640_ConfigCrop(void);  /* 配置 DCMI 硬件裁剪成 240x240 */

void OV5640_SetWindow240();        /* 已废弃：改用 Set_Framesize + ConfigCrop */

/* 颜色调整 */
void OV5640_SetWB(int8_t warm);                  /* 白平衡：-4~+4，正=偏暖，负=偏冷，0=自动 */
void OV5640_SetSaturation(uint8_t u, uint8_t v); /* 饱和度 UV adjust：默认 0x40/0x10 */

void OV5640_ShowImage(void);
void OV5640_ShowFPS(void);

#endif //H743_LED_INT_OV5640_H