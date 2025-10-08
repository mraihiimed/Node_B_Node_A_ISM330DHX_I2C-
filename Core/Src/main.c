/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "can.h"
#include "usart.h"
#include "gpio.h"
#include <stdio.h>

#include "vehiclefulectri.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
CAN_TxHeaderTypeDef TxHeader;
CAN_RxHeaderTypeDef RxHeader;
uint8_t TxData[8];
uint8_t RxData[8];
uint32_t TxMailbox;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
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
  MX_CAN1_Init();
  MX_USART2_UART_Init();
  printf("USART is working!\r\n");
  printf("USART test: value = %.2f\n", 123.45);


  /* USER CODE BEGIN 2 */
  // Start CAN peripheral
  if (HAL_CAN_Start(&hcan1) != HAL_OK)
  {
    Error_Handler();
  }
  // Start UART peripheral

  if ( HAL_UART_Init(&huart2) != HAL_OK)
    {
      Error_Handler();
    }

  // Enable CAN RX interrupt
  if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
  {
    Error_Handler();
  }

  // Configure CAN TX Header
  TxHeader.DLC = 8;
  TxHeader.IDE = CAN_ID_STD;
  TxHeader.RTR = CAN_RTR_DATA;
  TxHeader.StdId = 0x321;

  // Load sample data
  TxData[0] = 0x11;
  TxData[1] = 0x22;
  TxData[2] = 0x33;
  TxData[3] = 0x44;
  TxData[4] = 0x55;
  TxData[5] = 0x66;
  TxData[6] = 0x77;
  TxData[7] = 0x88;


  vehicleInfo_T Vehcile_Status = {
      .vehicleSpeed = 55.36,
      .vehiclespeedstatus = 2,
      .VehicleTemp = 52.44,
      .VehiclePressure = 13.66,
  };

  EngineeInfo_T Vehcile_engine_Data={
     .EngineeRPM=13.6,
     .EngineeTemp=42.1,
     .EngineePressure=5.1,
     .Engineeweight=3.9,
  };

  FuelStatus_T Vehcile_fuel_Status={
     .FuelLevel = 75.0,
     .FuelPressure = 3.2,
     .FuelTemperature = 25.0,
     .FuelQuality = 1,

  };

  TireStatus_T Vehcile_Tire_Status={
     .TirePressureFL = 32.0,
     .TirePressureFR = 32.0,
     .TirePresseRL = 30.5,
     .TirePressureRR = 30.5,
  };

  ClimateControl_T  Vehcile_Climate_Control={
     .ACStatus = 1,
     .CabinTemp = 22.0,
     .FanSpeed = 3,
     .AirQuality = 1,

  };

  NavigationStatus_T Vehcile_Navigation_Status={
     .GPS_Latitude = 50.1109,
     .GPS_Longitude = 8.6821,
     .GPS_Accuracy = 5.0,
     .NavigationStatus = 1,

  };

  BatteryStatus_T Vehcile_Battery_Status={
     .BatteryVoltage = 12.6,
     .BatteryCurrent = 1.5,
     .BatteryHealth = 2,
     .BatteryTemp = 30.0,

  };
  /* USER CODE END 2 */
  printf("\tBefore population\r\n");
  PrintTelemetryStatus(Vehcile_Status);
  PrintEngineStatus(Vehcile_engine_Data);
  /*****************************************/
  PrintFuelSystemStatus(Vehcile_fuel_Status);
  PrintBatteryStatus(Vehcile_Battery_Status);
  PrintNavigationStatus(Vehcile_Navigation_Status);
  PrintClimateControl(Vehcile_Climate_Control);
  PrintTirePressure(Vehcile_Tire_Status);


  /*************************/

  /*************************/

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
       {
	    // Send CAN message
	    if (HAL_CAN_AddTxMessage(&hcan1, &TxHeader, TxData, &TxMailbox) != HAL_OK)
	    {
	      Error_Handler();
	    }
        PopulateTestTelemetryData( &Vehcile_Status,
        &Vehcile_engine_Data,
        &Vehcile_fuel_Status,
        &Vehcile_Tire_Status,
        &Vehcile_Climate_Control,
        &Vehcile_Navigation_Status,
        &Vehcile_Battery_Status);  // Inject test data
	    /************************/
        printf("\t\t After population population\r\n");


	    PrintTelemetryStatus(Vehcile_Status);
	    PrintEngineStatus(Vehcile_engine_Data);
	    /*****************************************/
	    PrintFuelSystemStatus(Vehcile_fuel_Status);
	    PrintBatteryStatus(Vehcile_Battery_Status);
	    PrintNavigationStatus(Vehcile_Navigation_Status);
	    PrintClimateControl(Vehcile_Climate_Control);
	    PrintTirePressure(Vehcile_Tire_Status);
	    /*****************************************/
	    printf("\t\t End population population\r\n");
	    // Wait 1 second
	    HAL_Delay(20000); // just idle loop
	  }
  /* USER CODE END 3 */
}


void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef RxHeader;
    uint8_t RxData[8];

    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &RxHeader, RxData);

    handleCANRxMessage(RxHeader.StdId, RxData, RxHeader.DLC);

    HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);  // Blink LED when message received
}



/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 180;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1); // stay here on error
}

#ifdef  USE_FULL_ASSERT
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
