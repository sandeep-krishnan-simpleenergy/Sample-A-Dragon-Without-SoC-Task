/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l5xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "cmsis_os.h"
#include "queue.h"
#include "uds_app.h"
#include "comm_manager.h"
#include "masterConfig.h"

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
extern I2C_HandleTypeDef hi2c1;
extern I2C_HandleTypeDef hi2c3;
extern ADC_HandleTypeDef hadc1;
extern FDCAN_HandleTypeDef hfdcan1;
extern DMA_HandleTypeDef hdma_adc1;
extern SMBUS_HandleTypeDef hsmbus1;
extern I2C_HandleTypeDef hi2c3;
extern IWDG_HandleTypeDef hiwdg;

extern osThreadId_t watchdogHandle;
extern osThreadId_t CompanionReadHandle;
extern volatile unsigned long ulHighFrequencyTimerTicks;
#define BREAK break
//extern IWDG_HandleTypeDef hiwdg;

#define D_POT_SLAVE_ADDR (0x2E)
#define D_POT_WIPER_VALUE  MASTER_CONFIGURATION_DIPOT_WIPER_VALUE
#define DO_WRITE_OPERATION    0U
#define DO_READ_OPERATION     1U

extern void ADC1_INIT(void);
extern void DMA_INIT(void);
void Delay_us(uint16_t);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define REV_ID1_Pin GPIO_PIN_13
#define REV_ID1_GPIO_Port GPIOC
#define SCL_I2C_CSA_Pin GPIO_PIN_0
#define SCL_I2C_CSA_GPIO_Port GPIOC
#define SDA_I2C_CSA_Pin GPIO_PIN_1
#define SDA_I2C_CSA_GPIO_Port GPIOC
#define BAT_VOLT_SENSE_Pin GPIO_PIN_0
#define BAT_VOLT_SENSE_GPIO_Port GPIOA
#define VSENSE_VBATN_FUSE_Pin GPIO_PIN_1
#define VSENSE_VBATN_FUSE_GPIO_Port GPIOA
#define VSENSE_VBATP_Pin GPIO_PIN_2
#define VSENSE_VBATP_GPIO_Port GPIOA
#define VSENSE_VBATN_PACK_Pin GPIO_PIN_3
#define VSENSE_VBATN_PACK_GPIO_Port GPIOA
#define VSENSE_VBATN_JN_Pin GPIO_PIN_4
#define VSENSE_VBATN_JN_GPIO_Port GPIOA
#define TEMP_SENSE_CHG_Pin GPIO_PIN_5
#define TEMP_SENSE_CHG_GPIO_Port GPIOA
#define TEMP_SENSE_DSG_Pin GPIO_PIN_6
#define TEMP_SENSE_DSG_GPIO_Port GPIOA
#define NTC_5_Pin GPIO_PIN_7
#define NTC_5_GPIO_Port GPIOA
#define NTC_1_Pin GPIO_PIN_4
#define NTC_1_GPIO_Port GPIOC
#define NTC_2_Pin GPIO_PIN_5
#define NTC_2_GPIO_Port GPIOC
#define NTC_3_Pin GPIO_PIN_0
#define NTC_3_GPIO_Port GPIOB
#define NTC_4_Pin GPIO_PIN_1
#define NTC_4_GPIO_Port GPIOB
#define SCP_LATCH_Pin GPIO_PIN_2
#define SCP_LATCH_GPIO_Port GPIOB
#define SCP_LATCH_EXTI_IRQn EXTI2_IRQn
#define RESET_LATCH_SCP_Pin GPIO_PIN_10
#define RESET_LATCH_SCP_GPIO_Port GPIOB
#define EP_WP_Pin GPIO_PIN_11
#define EP_WP_GPIO_Port GPIOB
#define EP_SCL_Pin GPIO_PIN_13
#define EP_SCL_GPIO_Port GPIOB
#define EP_SDA_Pin GPIO_PIN_14
#define EP_SDA_GPIO_Port GPIOB
#define EN_VOLT_SENSE_Pin GPIO_PIN_15
#define EN_VOLT_SENSE_GPIO_Port GPIOB
#define REV_ID0_Pin GPIO_PIN_6
#define REV_ID0_GPIO_Port GPIOC
#define DOCK_EN_MCU_Pin GPIO_PIN_7
#define DOCK_EN_MCU_GPIO_Port GPIOC
#define KEY_IN_Pin GPIO_PIN_8
#define KEY_IN_GPIO_Port GPIOC
#define GATE_FET_PCHG_BSW_Pin GPIO_PIN_9
#define GATE_FET_PCHG_BSW_GPIO_Port GPIOC
#define GATE_FET_PCHG_WAKE_Pin GPIO_PIN_8
#define GATE_FET_PCHG_WAKE_GPIO_Port GPIOA
#define GATE_FET_CHG_Pin GPIO_PIN_9
#define GATE_FET_CHG_GPIO_Port GPIOA
#define GATE_FET_DSG_Pin GPIO_PIN_10
#define GATE_FET_DSG_GPIO_Port GPIOA
#define LED_TEST_Pin GPIO_PIN_10
#define LED_TEST_GPIO_Port GPIOC
#define LED_RED_Pin GPIO_PIN_11
#define LED_RED_GPIO_Port GPIOC
#define LED_GREEN_Pin GPIO_PIN_12
#define LED_GREEN_GPIO_Port GPIOC
#define HW_ID0_Pin GPIO_PIN_2
#define HW_ID0_GPIO_Port GPIOD
#define COMP_RST_Pin GPIO_PIN_5
#define COMP_RST_GPIO_Port GPIOB
#define BUCK_EN_MCU_Pin GPIO_PIN_6
#define BUCK_EN_MCU_GPIO_Port GPIOB
#define HW_ID0B7_Pin GPIO_PIN_7
#define HW_ID0B7_GPIO_Port GPIOB
#define SCL_SMBUS_MCU_Pin GPIO_PIN_8
#define SCL_SMBUS_MCU_GPIO_Port GPIOB
#define SDA_SMBUS_MCU_Pin GPIO_PIN_9
#define SDA_SMBUS_MCU_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
extern QueueHandle_t  errWriteHandlerQueue,errReadHandlerQueue,flashWriteHandlerQueue,flashReadHandlerQueue;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
