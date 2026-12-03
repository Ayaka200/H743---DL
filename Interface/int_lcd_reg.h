//
// Created by 23029 on 2026/12/1.
// ST7789 指令 / 寄存器位定义
// 命令码以 ST7789P3 为准，ST7789V/VW 个别命令略有差异，以对应 datasheet 为准
//

#ifndef H743_LED_INT_LCD_REG_H
#define H743_LED_INT_LCD_REG_H

#include "main.h"

/* ============================ Table 1 通用命令 ============================ */

#define ST7789_NOP        0x00U   /* 空操作 */
#define ST7789_SWRESET    0x01U   /* 软件复位（复位后等 5ms，睡眠中复位后等 120ms） */
#define ST7789_RDDID      0x04U   /* 读显示 ID */
#define ST7789_RDDST      0x09U   /* 读显示状态 */
#define ST7789_RDDPM      0x0AU   /* 读电源模式 */
#define ST7789_RDDMADCTL  0x0BU   /* 读 MADCTL */
#define ST7789_RDDCOLMOD  0x0CU   /* 读像素格式 */
#define ST7789_RDDIM      0x0DU   /* 读图像模式 */
#define ST7789_RDDSM      0x0EU   /* 读信号模式 */
#define ST7789_RDDSDR     0x0FU   /* 读自诊断结果 */

#define ST7789_SLPIN      0x10U   /* 进入睡眠 */
#define ST7789_SLPOUT     0x11U   /* 退出睡眠（后等 >=120ms） */
#define ST7789_PTLON      0x12U   /* 局部显示模式开 */
#define ST7789_NORON      0x13U   /* 正常显示模式开 */

#define ST7789_INVOFF     0x20U   /* 关闭反色 */
#define ST7789_INVON      0x21U   /* 开启反色 */
#define ST7789_GAMSET     0x26U   /* Gamma 曲线选择 */
#define ST7789_DISPOFF    0x28U   /* 关闭显示输出 */
#define ST7789_DISPON     0x29U   /* 开启显示输出 */
#define ST7789_CASET      0x2AU   /* 列地址设置（X 窗口） */
#define ST7789_RASET      0x2BU   /* 行地址设置（Y 窗口） */
#define ST7789_RAMWR      0x2CU   /* 写显存 */
#define ST7789_RAMRD      0x2EU   /* 读显存 */

#define ST7789_PTLAR      0x30U   /* 局部区域设置 */
#define ST7789_VSCRDEF    0x33U   /* 垂直滚动定义 */
#define ST7789_TEOFF      0x34U   /* 撕裂效应线关 */
#define ST7789_TEON       0x35U   /* 撕裂效应线开 */
#define ST7789_MADCTL     0x36U   /* 内存访问控制（旋转/镜像/RGB-BGR） */
#define ST7789_VSCSAD     0x37U   /* 垂直滚动起始地址 */
#define ST7789_IDMOFF     0x38U   /* 空闲模式关 */
#define ST7789_IDMON      0x39U   /* 空闲模式开 */
#define ST7789_COLMOD     0x3AU   /* 接口像素格式 */
#define ST7789_WRMEMC     0x3CU   /* 连续写显存 */
#define ST7789_RDMEMC     0x3EU   /* 连续读显存 */

#define ST7789_STE        0x44U   /* 设置撕裂扫描线 */
#define ST7789_GSCAN      0x45U   /* 读扫描线 */

#define ST7789_WRDISBV    0x51U   /* 写显示亮度 */
#define ST7789_RDDISBV    0x52U   /* 读显示亮度 */
#define ST7789_WRCTRLD    0x53U   /* 写控制显示 */
#define ST7789_RDCTRLD    0x54U   /* 读控制显示值 */
#define ST7789_WRCACE     0x55U   /* 写 CABC 与色彩增强 */
#define ST7789_RDCABC     0x56U   /* 读 CABC */
#define ST7789_WRCABCMB  0x5EU   /* 写 CABC 最小亮度 */
#define ST7789_RDCABCMB  0x5FU   /* 读 CABC 最小亮度 */

#define ST7789_RDABCSDR   0x68U   /* 读自动亮度自诊断结果 */

#define ST7789_RDID1      0xDAU   /* 读 ID1（厂家 ID，0x78） */
#define ST7789_RDID2      0xDBU   /* 读 ID2（版本 ID，0x78） */
#define ST7789_RDID3      0xDCU   /* 读 ID3（芯片 ID，0x2E） */

/* ============================ Table 2 扩展命令 ============================ */
/* 使用本表多数命令前需先发送 ST7789_CMD2EN 解锁 */

#define ST7789_RAMCTRL    0xB0U   /* RAM 控制 */
#define ST7789_RGBCTRL    0xB1U   /* RGB 接口控制 */
#define ST7789_PORCTRL    0xB2U   /* Porch 设置 */
#define ST7789_FRCTRL1    0xB3U   /* 帧率控制 1（局部/空闲） */
#define ST7789_PARCTRL    0xB5U   /* 局部模式控制 */
#define ST7789_PWRSAVCTRL 0xB6U   /* 省电控制 */
#define ST7789_GCTRL      0xB7U   /* 栅极控制（VGH/VGL） */
#define ST7789_GTADJ      0xB8U   /* 栅极导通时序调整 */
#define ST7789_DGMEN      0xBAU   /* 数字 Gamma 使能 */
#define ST7789_VCOMS      0xBBU   /* VCOM 电压设置 */

#define ST7789_LCMCTRL    0xC0U   /* LCM 控制 */
#define ST7789_IDSET      0xC1U   /* ID 代码设置 */
#define ST7789_VRHEN      0xC2U   /* VRH 命令使能 */
#define ST7789_VRHS       0xC3U   /* VRH 电压设置 */
/* #define ST7789_VDVS     0xC4U  */  /* VDV 设置，仅 ST7789V 版本，P3 未定义 */
#define ST7789_VCMOFSET   0xC5U   /* VCOMS 偏移设置 */
#define ST7789_FRCTRL2    0xC6U   /* 正常模式帧率控制 */
#define ST7789_CABCCTRL   0xC7U   /* CABC 控制 */
#define ST7789_REGSEL1    0xC8U   /* 寄存器值选择 1 */
#define ST7789_REGSEL2    0xCAU   /* 寄存器值选择 2 */
#define ST7789_PWMFRSEL   0xCCU   /* PWM 频率选择 */

#define ST7789_PWCTRL1    0xD0U   /* 电源控制 1 */
#define ST7789_VAPVANEN   0xD2U   /* VAP/VAN 输出使能 */
#define ST7789_GATESEL    0xD6U   /* 睡眠模式栅极输出选择 */
#define ST7789_CMD2EN     0xDFU   /* Table 2 命令使能（解锁扩展命令） */

#define ST7789_PVGAMCTRL  0xE0U   /* 正向电压 Gamma 控制 */
#define ST7789_NVGAMCTRL  0xE1U   /* 负向电压 Gamma 控制 */
#define ST7789_DGMLUTR    0xE2U   /* 红色数字 Gamma 查找表 */
#define ST7789_DGMLUTB    0xE3U   /* 蓝色数字 Gamma 查找表 */
#define ST7789_GATECTRL   0xE4U   /* 栅极控制 */
#define ST7789_SPI2EN     0xE7U   /* SPI2 使能 */
#define ST7789_PWCTRL2    0xE8U   /* 电源控制 2 */
#define ST7789_EQCTRL     0xE9U   /* 均衡时间控制 */

#define ST7789_PROMCTRL   0xECU   /* 编程模式控制 */
#define ST7789_PROMEN     0xFAU   /* 编程模式使能 */
#define ST7789_NVMSET     0xFCU   /* NVM 设置 */
#define ST7789_PROMACT    0xFEU   /* 编程动作执行 */

/* ============================ MADCTL (0x36) 位定义 ============================ */

#define ST7789_MADCTL_MY   0x80U  /* 行地址翻转（Bottom-Top） */
#define ST7789_MADCTL_MX   0x40U  /* 列地址翻转（Right-Left） */
#define ST7789_MADCTL_MV   0x20U  /* 行列交换（转置，90/270 度旋转） */
#define ST7789_MADCTL_ML   0x10U  /* 垂直刷新方向反转 */
#define ST7789_MADCTL_RGB  0x00U  /* RGB 色序 */
#define ST7789_MADCTL_BGR  0x08U  /* BGR 色序（红蓝颠倒时使用） */
#define ST7789_MADCTL_MH   0x04U  /* 水平刷新方向反转 */

/* ============================ COLMOD (0x3A) 像素格式 ============================ */

#define ST7789_COLMOD_RGB444  0x33U  /* 12bit/pixel，4096 色 */
#define ST7789_COLMOD_RGB565  0x55U  /* 16bit/pixel，65K 色 */
#define ST7789_COLMOD_RGB666  0x66U  /* 18bit/pixel，262K 色 */

/* ============================ GAMSET (0x26) Gamma 曲线 ============================ */

#define ST7789_GAMSET_G22  0x01U  /* 曲线 1：G2.2 */
#define ST7789_GAMSET_G18  0x02U  /* 曲线 2：G1.8 */
#define ST7789_GAMSET_G25  0x04U  /* 曲线 3：G2.5 */
#define ST7789_GAMSET_G10  0x08U  /* 曲线 4：G1.0 */

#endif //H743_LED_INT_LCD_REG_H
