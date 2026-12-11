//
// Created by 23029 on 2026/12/7.
//

#include "int_ov5640.h"
#include "dcmi_ov5640_cfg.h"
#include "dcmi.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c4;
extern DCMI_HandleTypeDef hdcmi;

static  uint8_t cap_idx = 0;        // 正在写入的缓冲区 A B
volatile uint8_t frame_ready = 0;   //
volatile uint8_t ready_idx  = 0;    // 已准备的缓冲区
volatile uint8_t cam_err = 0;       // 错误标志位
volatile uint32_t cam_cnt = 0;
uint16_t cam_buf[2][LCD_WIDTH * LCD_HEIGHT] __attribute__((section(".ram_axi")));        // 摄像头缓冲A区


void HAL_DCMI_FrameEventCallback(DCMI_HandleTypeDef *h)
{
    ready_idx = cap_idx;
    frame_ready = 1;
    cap_idx ^= 1;
    cam_cnt++;
    HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_SNAPSHOT,(uint32_t)cam_buf[cap_idx],28800);


}

void HAL_DCMI_ErrorCallback(DCMI_HandleTypeDef *h)
{
    cam_err = 1;
}

uint8_t OV5640_WriteReg(uint16_t addr, uint8_t val)
{
    return (HAL_I2C_Mem_Write(&hi2c4, OV5640_I2C_ADDR, addr,
                              I2C_MEMADD_SIZE_16BIT, &val, 1, 100) == HAL_OK);
}

uint8_t OV5640_ReadReg(uint16_t addr)
{
    uint8_t val = 0;
    HAL_I2C_Mem_Read(&hi2c4, OV5640_I2C_ADDR, addr,
                     I2C_MEMADD_SIZE_16BIT, &val, 1, 100);
    return val;
}

uint16_t OV5640_ReadID(void)
{
    uint16_t id = 0;
    id  = (uint16_t)(OV5640_ReadReg(OV5640_REG_CHIPID_H) << 8);
    id |= OV5640_ReadReg(OV5640_REG_CHIPID_L);
    return id;      /* 正常应为 0x5640 */
}

/**
 * @brief  按 dcmi_ov5640_cfg.h 里的 OV5640_INIT_Config 表初始化 sensor
 * @retval 写入后回读不一致的条数（0 表示 254 条全部成功）
 * @note   表里没有结束标记，长度必须用 sizeof 计算；
 *         开头 0x3008=0x42 进待机，末尾 0x3008=0x02 才退出待机开输出，
 *         顺序不能改。
 */
uint32_t OV5640_Init(void)
{
    const uint32_t n = sizeof(OV5640_INIT_Config) / sizeof(OV5640_INIT_Config[0]);
    uint32_t fail = 0;

    for (uint32_t i = 0; i < n; i++)
    {
        uint16_t addr = OV5640_INIT_Config[i][0];
        uint8_t  val  = (uint8_t)OV5640_INIT_Config[i][1];
        uint8_t  rb;

        OV5640_WriteReg(addr, val);
        rb = OV5640_ReadReg(addr);

        if (rb != val)
        {
            printf("OV5640 cfg fail [%lu] 0x%04X: wr=0x%02X rd=0x%02X\r\n",
                   (unsigned long)i, addr, val, rb);
            fail++;
        }
    }

    /* 启动第一次采集，无条件执行 */
    HAL_DCMI_Start_DMA(&hdcmi, DCMI_MODE_SNAPSHOT,
                       (uint32_t)cam_buf, 28800);

    return fail;
}

/**
 * @brief  让 DCMI 从 sensor 的 400x300 画面里裁出中间的 240x240
 * @note   CAPCNT 单位是字节，RGB565 一个像素 2 字节，所以要 *2-1；
 *         必须在 HAL_DCMI_Start_DMA 之前调用。
 */
void OV5640_ConfigCrop(void)
{
    const uint32_t SENSOR_W = 2592;    /* 0x3804/05 = 0x0A3F */
    const uint32_t SENSOR_H = 1944;    /* 0x3806/07 = 0x079B */

    HAL_DCMI_ConfigCrop(&hdcmi,
        160,        /* ← 从 2352 改回 160 */
        29,
        LCD_WIDTH * 2 - 1,      /* 479 */
        LCD_HEIGHT - 1);        /* 239 */
    HAL_DCMI_EnableCrop(&hdcmi);
}

void OV5640_SetWindow240(void)
{
    OV5640_WriteReg(0x3008, 0x42);

    OV5640_WriteReg(0x3800, 0x05); OV5640_WriteReg(0x3801, 0x30);  /* HS = 1328 */
    OV5640_WriteReg(0x3804, 0x07); OV5640_WriteReg(0x3805, 0x0F);  /* HE = 1803 */

    OV5640_WriteReg(0x3814, 0x31);
    OV5640_WriteReg(0x3815, 0x31);
    OV5640_WriteReg(0x3821, 0x01);   /* 水平像素合并(binning)使能：参考例程值，缺失会导致图像变灰 */

    OV5640_WriteReg(0x3808, 0x00); OV5640_WriteReg(0x3809, 0xF0);
    OV5640_WriteReg(0x380A, 0x00); OV5640_WriteReg(0x380B, 0xF0);

    OV5640_WriteReg(0x3810, 0x00); OV5640_WriteReg(0x3811, 0x00);
    OV5640_WriteReg(0x3812, 0x00); OV5640_WriteReg(0x3813, 0x00);

    OV5640_WriteReg(0x3008, 0x02);
}

/* ================= 颜色调整 ================= */

/**
  * @brief  白平衡微调（画面偏冷/偏暖时校正）
  * @param  warm: -4 ~ +4
  *             >0 偏暖（R 增益升、B 增益降）
  *             <0 偏冷（B 增益升、R 增益降）
  *             0   恢复自动白平衡（默认）
  * @note   手动白平衡增益为 Q10 定点数：0x0400 = 1.0x
  *         R = 0x3400/0x3401  G = 0x3402/0x3403  B = 0x3404/0x3405
  *         在开始采集前调用；运行中动态改请配合 group 3 写入
  */
void OV5640_SetWB(int8_t warm)
{
    if (warm > 4)  warm = 4;
    if (warm < -4) warm = -4;

    if (warm == 0)
    {
        /* 恢复自动白平衡 */
        OV5640_WriteReg(0x3406, 0x00);
        OV5640_WriteReg(0x3400, 0x04); OV5640_WriteReg(0x3401, 0x00);
        OV5640_WriteReg(0x3402, 0x04); OV5640_WriteReg(0x3403, 0x00);
        OV5640_WriteReg(0x3404, 0x04); OV5640_WriteReg(0x3405, 0x00);
        return;
    }

    {
        uint16_t r_gain = 0x0400u + (int16_t)warm * 0x0030u;
        uint16_t b_gain = 0x0400u - (int16_t)warm * 0x0030u;

        OV5640_WriteReg(0x3406, 0x01);          /* 手动白平衡 */
        OV5640_WriteReg(0x3400, (uint8_t)(r_gain >> 8));
        OV5640_WriteReg(0x3401, (uint8_t)(r_gain & 0xFFu));
        OV5640_WriteReg(0x3402, 0x04);          /* G 保持 1.0x */
        OV5640_WriteReg(0x3403, 0x00);
        OV5640_WriteReg(0x3404, (uint8_t)(b_gain >> 8));
        OV5640_WriteReg(0x3405, (uint8_t)(b_gain & 0xFFu));
    }
}

/**
  * @brief  饱和度（UV adjust）调节，画面发灰时加大
  * @param  u: 0x20 ~ 0x80，默认 0x40
  * @param  v: 0x08 ~ 0x40，默认 0x10
  * @note   走 group 3 写入，运行中修改立即生效（参照参考例程写法）
  */
void OV5640_SetSaturation(uint8_t u, uint8_t v)
{
    OV5640_WriteReg(0x3212, 0x03);              /* 开始 group 3 */
    OV5640_WriteReg(0x5583, u);
    OV5640_WriteReg(0x5584, v);
    OV5640_WriteReg(0x3212, 0x13);              /* 结束 group 3 */
    OV5640_WriteReg(0x3212, 0xA3);              /* 启用（立即生效） */
}

/**
 * @brief 摄像头展示画面
 */
void OV5640_ShowImage(void) {

    if (cam_err == 0) {
        if (frame_ready)
        {
            frame_ready = 0;
            // HAL_DCMI_Stop(&hdcmi);

            Int_LCD_ShowImage16(0, 0, LCD_WIDTH, LCD_HEIGHT,
                                (const uint8_t *)cam_buf[ready_idx]);

        }
    }
    else {
        cam_err = 0;
        HAL_DCMI_Start_DMA(&hdcmi,DCMI_MODE_SNAPSHOT,(uint32_t)cam_buf,28800);
    }



}

void OV5640_ShowFPS(void) {

    static uint32_t last_tick = 0;      /* 上次测量时刻（ms） */
    static uint32_t last_cnt  = 0;      /* 上次测量时的帧计数 */
    static uint32_t cur_fps   = 0;      /* 当前显示的帧率 */

    uint32_t now = HAL_GetTick();

    /* 数值每秒更新一次 */
    if ((now - last_tick) >= 1000) {

        uint32_t cnt = cam_cnt;
        cur_fps = (cnt - last_cnt) * 1000u / (now - last_tick);

        last_tick = now;
        last_cnt  = cnt;
    }

    /* 文字每帧都重画：否则会被下一帧摄像头画面整屏覆盖，看起来一直闪 */
    Int_LCD_ShowFloatNum(0, 0, (double)cur_fps, 2, 2,
                         LCD_FONT_8x16, LCD_RED, LCD_BLACK);
}

