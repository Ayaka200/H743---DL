/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "bdma.h"
#include "dcmi.h"
#include "dma.h"
#include "i2c.h"
#include "spi.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "int_lcd.h"
#include "int_lcd_img.h"
#include "int_lcd_reg.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MPU Configuration--------------------------------------------------------*/
  MPU_Config();

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_BDMA_Init();
  MX_DMA_Init();
  MX_SPI6_Init();
  MX_DCMI_Init();
  MX_I2C4_Init();
  /* USER CODE BEGIN 2 */
  /* lcd_fb 帧缓冲位于 D2 SRAM（0x30000000），H7 默认关闭 D2 SRAM 时钟，
     访问前必须先使能，否则总线错误 -> HardFault -> 黑屏 */
  __HAL_RCC_D2SRAM1_CLK_ENABLE();
  __HAL_RCC_D2SRAM2_CLK_ENABLE();
  __HAL_RCC_D2SRAM3_CLK_ENABLE();
  Int_LCD_Init(ST7789_INVON,0x01);
  Int_LCD_Clear();
  Int_LCD_Fill(LCD_BLACK);
  // Int_LCD_SetRotation(0);
  // Int_LCD_ShowImage16(0,0,240,240,Int_LCD_Image);
  //  Int_LCD_Updata();                    /* 第一次刷屏（阻塞，之后只刷脏区域） */
  // Int_LCD_Clear();
  uint8_t addr1,addr2;
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    // Int_LCD_ShowChinese(96,0,"斯",LCD_BLACK,LCD_WHITE);
    // Int_LCD_ShowChinese(112,0,"卡",LCD_BLACK,LCD_WHITE);
    // Int_LCD_ShowChinese(128,0,"蒂",LCD_BLACK,LCD_WHITE);
    HAL_I2C_Mem_Read(&hi2c4, 0x78, 0x300A, I2C_MEMADD_SIZE_16BIT, &addr1, 1, 1000);
    HAL_I2C_Mem_Read(&hi2c4, 0x78, 0x300B, I2C_MEMADD_SIZE_16BIT, &addr2, 1, 1000);

    Int_LCD_ShowHexNum(96,50,addr1,2,LCD_FONT_8x16,LCD_WHITE,LCD_BLACK);
    Int_LCD_ShowHexNum(112,50,addr2,2,LCD_FONT_8x16,LCD_WHITE,LCD_BLACK);
    HAL_Delay(200);
    HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_7);
    HAL_Delay(200);
    Int_LCD_Updata();                  /* 只刷“斯卡蒂”那一小块脏区域 */

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Supply configuration update enable
  */
  HAL_PWREx_ConfigSupply(PWR_LDO_SUPPLY);

  /** Configure the main internal regulator output voltage
  */
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE0);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 5;
  RCC_OscInitStruct.PLL.PLLN = 192;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_2;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOWIDE;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_D3PCLK1|RCC_CLOCKTYPE_D1PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.SYSCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_APB3_DIV2;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_APB1_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_APB2_DIV2;
  RCC_ClkInitStruct.APB4CLKDivider = RCC_APB4_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/* MPU Configuration */

/**
  * @brief  MPU（内存保护单元）配置
  * @note   本工程的核心诉求是“让 CPU 和 DMA 看到同一份数据”，因此分两步：
  *
  *         一、Region 0：继承 CubeMX 默认的背景区域
  *            Base=0x00000000、Size=4GB，用 SubRegionDisable=0x87 挖掉
  *            子区 0/1/2/7（0x0000_0000~0x5FFF_FFFF 与 0xE000_0000 以上），
  *            只把 0x6000_0000~0xDFFF_FFFF 这片外设/外部存储器设成 No Access，
  *            起到“未定义区域禁止访问”的保护作用。
  *
  *         二、Region 1~3：把所有 DMA 会用到的 SRAM 显式声明为
  *            Normal、Non-cacheable、Shareable（TEX=1, C=0, B=0）。
  *            原因：Cortex-M7 复位后默认内存属性是 Write-back Cacheable，
  *            一旦调用 SCB_EnableDCache()，就会出现两类不一致：
  *              - CPU 写缓冲 -> 数据停在 Cache，DMA 读物理内存拿到旧值；
  *              - DMA 写缓冲 -> CPU 读命中 Cache，拿到的还是旧画面。
  *            声明成 Non-cacheable 后，CPU 的读写直达 SRAM，
  *            与 BDMA / DMA1 天然一致，省掉所有 clean/invalidate 操作。
  *
  *         Region 分配：
  *            Region1  0x2400_0000  512KB  AXI SRAM：摄像头帧缓冲(规划) / lcd_fb
  *            Region2  0x3000_0000  512KB  D2  SRAM：当前 lcd_fb 所在(.ram_d2)
  *            Region3  0x3800_0000   64KB  D3  SRAM4：SPI 发送缓冲 line(.ram_d3)
  *
  *         注意：
  *            1. 必须在 SCB_EnableDCache() 之前调用，否则属性切换时序不确定；
  *            2. Region 大小必须是 2 的幂，且基地址按大小对齐；
  *            3. Region 之间不要重叠，编号越大优先级越高；
  *            4. D2 实际只有 288KB，这里按 512KB 覆盖到 0x307F_FFFF，
  *               多出的部分为保留地址，不会被真正访问。
  */
void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* 先关闭 MPU，配置过程中不生效，避免中间状态触发 MemManage 异常 */
  HAL_MPU_Disable();

  /** Region 0: CubeMX 默认背景区域，保持不变
  */
  MPU_InitStruct.Enable = MPU_REGION_ENABLE;
  MPU_InitStruct.Number = MPU_REGION_NUMBER0;
  MPU_InitStruct.BaseAddress = 0x0;
  MPU_InitStruct.Size = MPU_REGION_SIZE_4GB;
  MPU_InitStruct.SubRegionDisable = 0x87;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL0;
  MPU_InitStruct.AccessPermission = MPU_REGION_NO_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /* ================== Region 1~3：DMA 缓冲专用属性 ==================
   * 以下三个 region 共用同一套属性，只改 Number / BaseAddress / Size：
   *   TEX=1, C=0, B=0  -> Normal memory, Non-cacheable
   *   Shareable=1      -> 多主设备（CPU / BDMA / DMA1）共享，保证顺序可见
   *   Full Access      -> 特权/非特权都可读写
   *   禁止取指         -> 这块内存只放数据，不执行代码，降低跑飞风险
   */
  MPU_InitStruct.SubRegionDisable = 0x00;
  MPU_InitStruct.TypeExtField = MPU_TEX_LEVEL1;
  MPU_InitStruct.AccessPermission = MPU_REGION_FULL_ACCESS;
  MPU_InitStruct.DisableExec = MPU_INSTRUCTION_ACCESS_DISABLE;
  MPU_InitStruct.IsShareable = MPU_ACCESS_SHAREABLE;
  MPU_InitStruct.IsCacheable = MPU_ACCESS_NOT_CACHEABLE;
  MPU_InitStruct.IsBufferable = MPU_ACCESS_NOT_BUFFERABLE;

  /* Region 1：AXI SRAM 512KB
   * 规划给 OV5640 的 DCMI 帧缓冲（双乒乓约 230KB）以及 lcd_fb。
   * DCMI（D2 域）经 DMA1 写入，CPU 读取做显示，双方必须看到同一份数据。 */
  MPU_InitStruct.Number = MPU_REGION_NUMBER1;
  MPU_InitStruct.BaseAddress = 0x24000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /* Region 2：D2 SRAM
   * 当前 lcd_fb 通过 __attribute__((section(".ram_d2"))) 定位在 0x3000_0000。
   * D2 实际 288KB（SRAM1 128K + SRAM2 128K + SRAM3 32K），
   * 这里按 512KB 覆盖，多出的 0x3048_0000~0x307F_FFFF 为保留地址。 */
  MPU_InitStruct.Number = MPU_REGION_NUMBER2;
  MPU_InitStruct.BaseAddress = 0x30000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_512KB;
  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /* Region 3：D3 SRAM4 64KB
   * Int_LCD_Updata 里的发送缓冲 line 位于 .ram_d3。
   * BDMA 属于 D3 域，对 SRAM4 是同域直连，读取最可靠；
   * 千万不要把 DMA 缓冲放到 DTCM/ITCM，它们不挂在总线矩阵上，DMA 根本访问不到。 */
  MPU_InitStruct.Number = MPU_REGION_NUMBER3;
  MPU_InitStruct.BaseAddress = 0x38000000;
  MPU_InitStruct.Size = MPU_REGION_SIZE_64KB;
  HAL_MPU_ConfigRegion(&MPU_InitStruct);

  /* Enables the MPU */
  HAL_MPU_Enable(MPU_PRIVILEGED_DEFAULT);

}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
