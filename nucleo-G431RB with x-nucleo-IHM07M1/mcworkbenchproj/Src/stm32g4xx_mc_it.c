
/**
  ******************************************************************************
  * @file    stm32g4xx_mc_it.c
  * @author  Motor Control SDK Team, ST Microelectronics
  * @brief   Main Interrupt Service Routines.
  *          This file provides exceptions handler and peripherals interrupt
  *          service routine related to Motor Control for the STM32G4 Family.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under Ultimate Liberty license
  * SLA0044, the "License"; You may not use this file except in compliance with
  * the License. You may obtain a copy of the License at:
  *                             www.st.com/SLA0044
  *
  ******************************************************************************
  * @ingroup STM32G4xx_IRQ_Handlers
  */

/* Includes ------------------------------------------------------------------*/
#include "mc_config.h"
#include "mc_type.h"
//cstat -MISRAC2012-Rule-3.1
#include "mc_tasks.h"
//cstat +MISRAC2012-Rule-3.1
#include "parameters_conversion.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/** @addtogroup MCSDK
  * @{
  */

/** @addtogroup STM32G4xx_IRQ_Handlers STM32G4xx IRQ Handlers
  * @{
  */

/* USER CODE BEGIN PRIVATE */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/

/* USER CODE END PRIVATE */

void TIMx_BRK_M1_IRQHandler(void);
void SPD_TIM_M1_IRQHandler(void);

/**
  * @brief  This function handles TIMx global interrupt request for M1 Speed Sensor.
  * @param  None
  */
void SPD_TIM_M1_IRQHandler(void)
{
  /* USER CODE BEGIN SPD_TIM_M1_IRQn 0 */

  /* USER CODE END SPD_TIM_M1_IRQn 0 */

  /* HALL Timer Update IT always enabled, no need to check enable UPDATE state. */
  if (LL_TIM_IsActiveFlag_UPDATE(HALL_M1.TIMx) != 0U)
  {
    LL_TIM_ClearFlag_UPDATE(HALL_M1.TIMx);
    (void)HALL_TIMx_UP_IRQHandler(&HALL_M1);

    /* USER CODE BEGIN M1 HALL_Update */

    /* USER CODE END M1 HALL_Update   */
  }
  else
  {
    /* Nothing to do. */
  }

  /* HALL Timer CC1 IT always enabled, no need to check enable CC1 state. */
  if (LL_TIM_IsActiveFlag_CC1 (HALL_M1.TIMx) != 0)
  {
    LL_TIM_ClearFlag_CC1(HALL_M1.TIMx);
    TSK_SpeedTIM_task();

    /* USER CODE BEGIN M1 HALL_CC1 */

    /* USER CODE END M1 HALL_CC1 */
  }
  else
  {
    /* Nothing to do. */
  }

  if ((LL_TIM_IsActiveFlag_CC2 (HALL_M1.TIMx) != 0) && LL_TIM_IsEnabledIT_CC2(HALL_M1.TIMx))
  {
    LL_TIM_ClearFlag_CC2(HALL_M1.TIMx);

    if (RUN == Mci[M1].State)
    {
     (void)SixStep_StepCommution();
    }
    else
    {
      /* Nothing to do. */
    }
    LL_TIM_DisableIT_CC2(HALL_M1.TIMx); /* To avoid consecutive event when prescaler change. */

    /* USER CODE BEGIN M1 HALL_CC1 */

    /* USER CODE END M1 HALL_CC1 */
  }
  else
  {
    /* Nothing to do */
  }

  /* USER CODE BEGIN SPD_TIM_M1_IRQn 1 */

  /* USER CODE END SPD_TIM_M1_IRQn 1 */
}

/**
  * @brief  This function handles TIMx break-in interrupt request.
  * @param  None
  */
void TIMx_BRK_M1_IRQHandler(void)
{
  /* USER CODE BEGIN TIMx_BRK_M1_IRQn 0 */

  /* USER CODE END TIMx_BRK_M1_IRQn 0 */

  if (LL_TIM_IsActiveFlag_BRK(TIM1) != 0U)
  {
    LL_TIM_ClearFlag_BRK(TIM1);
    (void)PWMC_BRK_IRQHandler(&PWM_Handle_M1);
  }
  else
  {
    /* Nothing to do. */
  }

  if (LL_TIM_IsActiveFlag_BRK2(TIM1) != 0U)
  {
    LL_TIM_ClearFlag_BRK2(TIM1);
    (void)PWMC_BRK_IRQHandler(&PWM_Handle_M1);
  }
  else
  {
    /* Nothing to do. */
  }

  /* Systick is not executed due low priority so is necessary to call MC_Scheduler here. */
  MC_RunMotorControlTasks();

  /* USER CODE BEGIN TIMx_BRK_M1_IRQn 1 */

  /* USER CODE END TIMx_BRK_M1_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/**
  * @}
  */

/**
  * @}
  */
/******************* (C) COPYRIGHT 2026 STMicroelectronics *****END OF FILE****/
