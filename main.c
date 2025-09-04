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
#include "adc.h"
#include "dma.h"
#include "memorymap.h"
#include "usart.h"
#include "usb_device.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "USBD_CDC_IF.H"
#include "usb_device.h"
extern USBD_HandleTypeDef hUsbDeviceHS;
uint8_t Data_Test[2040]="I am STM32H753";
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
void PeriphCommonClock_Config(void);
static void MPU_Config(void);
/* USER CODE BEGIN PFP */
void Cache_Enable(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

    //ADC缓冲区（数据大小+帧头）
 extern uint16_t ADC_Value[ADCSIZE+1];            //ADC1
 extern uint16_t ADC_Value1[ADCSIZE+1];
	
 extern	uint16_t ADC2_Value[ADCSIZE+1];           //ADC2
 extern uint16_t ADC2_Value1[ADCSIZE+1];
	
 extern	uint16_t ADC3_Value[ADCSIZE+1];           //ADC3
 extern uint16_t ADC3_Value1[ADCSIZE+1];
	
	
	//ADC 数据存储完成标志位
 extern uint8_t buf0_ready ;           // adc1的两个缓冲区
 extern uint8_t buf1_ready ;
	
 extern uint8_t buf2_ready ;           // adc2的两个缓冲区
 extern uint8_t buf3_ready ;
	
 extern	uint8_t buf4_ready ;           // adc3的两个缓冲区
 extern uint8_t buf5_ready ;
 
 
 extern volatile uint8_t usb_tx_done;         //usb发送完成标志位
		
	uint32_t adc_clk;
	uint32_t count=0;
	uint32_t count3=0;
	
	uint8_t RxFlag=0;
	uint8_t RXBUF[2048];

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
//   Cache_Enable(); 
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

  /* Configure the peripherals common clocks */
  PeriphCommonClock_Config();

  /* USER CODE BEGIN SysInit */
	
  ADC_Value[0]=0x55AA;            //数据缓冲区的帧头，用于上位机解析数据
	ADC_Value1[0]=0x55AA;
	
	ADC2_Value[0]=0x66AA;
	ADC2_Value1[0]=0x66AA;
	
	ADC3_Value[0]=0x77AA;
	ADC3_Value1[0]=0x77AA;
	
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_USB_DEVICE_Init();
	MX_ADC1_Init();
  MX_ADC2_Init();
  MX_ADC3_Init();

  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
//HAL_UART_Transmit(&huart1, "123\r\n", 7, 100);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
	
//		 HAL_Delay(1000);
//		 
//		 CDC_Transmit_HS((uint8_t*)ADC_Value1, 8);
	    /*循环测速代码
//					if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED)  
//		{					
//				int8_t ret = CDC_Transmit_HS(Data_Test,sizeof(Data_Test) );					
//		}
		
	   	*/
		
		
		
		//数据发送代码    
		
		
 //ADC1,2,3的 缓冲区1
		if(buf0_ready&&buf2_ready&&buf4_ready)
  { 		  
		 if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED ) 
		 {
//			 count++;
//    usb_tx_done=0;
		  buf0_ready=0;
			buf2_ready=0;
			buf4_ready=0;
			 
		  CDC_Transmit_HS((uint8_t*)ADC_Value, sizeof(ADC_Value));
			CDC_Transmit_HS((uint8_t*)ADC2_Value, sizeof(ADC2_Value));
			CDC_Transmit_HS((uint8_t*)ADC3_Value, sizeof(ADC3_Value));
			
		 }
	 }
//		
//	
	  //ADC1,2,3的 缓冲区2
      if(buf1_ready&&buf3_ready&&buf5_ready)
	 {
			 if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED ) 
			 {
//      usb_tx_done=0;
//			count3++;
			    buf1_ready=0;
				  buf3_ready=0;
				  buf5_ready=0;
				 
	   	    CDC_Transmit_HS((uint8_t*)ADC_Value1, sizeof(ADC_Value1));
				  CDC_Transmit_HS((uint8_t*)ADC2_Value1, sizeof(ADC2_Value1));
				  CDC_Transmit_HS((uint8_t*)ADC3_Value1, sizeof(ADC3_Value1));			 
			 }
		 }

		 
	// 判断是否接收到数据	 
		 if(RxFlag==1)
 {
			 
		 RxFlag=0;
	 
		CDC_Transmit_HS((uint8_t*)RXBUF, sizeof(RXBUF));
    if(RXBUF[0]=='D')
		{
		 
			HAL_ADC_Stop(&hadc1);
			HAL_ADC_Stop(&hadc2); 
			HAL_ADC_Stop(&hadc3); 
			memset(RXBUF,0,2048);		
		}	 
		
			if(RXBUF[0]=='E')
		{
//			
//			CDC_Transmit_HS((uint8_t*)UserRxBufferHS, sizeof(UserRxBufferHS));
//			HAL_DMAEx_MultiBufferStart_IT(&hdma_adc1,(uint32_t)&ADC1->DR,(uint32_t)(ADC_Value+1),  (uint32_t)(ADC_Value1+1), ADCSIZE );
//			HAL_DMAEx_MultiBufferStart_IT(&hdma_adc2,(uint32_t)&ADC2->DR,(uint32_t)(ADC2_Value+1),  (uint32_t)(ADC2_Value1+1), ADCSIZE);
//      HAL_DMAEx_MultiBufferStart_IT(&hdma_adc3,(uint32_t)&ADC3->DR,(uint32_t)(ADC3_Value+1),  (uint32_t)(ADC3_Value1+1), ADCSIZE);

			HAL_ADC_Start(&hadc1);
			HAL_ADC_Start(&hadc2); 
			HAL_ADC_Start(&hadc3); 
	    memset(RXBUF,0,2048);	
		} 
			 
		 
		 }
//		 //ADC2的 缓冲区1
//			if(buf2_ready)
//{ 
//		
//	 if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED ) 
//	 {
////			 count++;
////    usb_tx_done=0;
//		buf2_ready=0;
//		CDC_Transmit_HS((uint8_t*)ADC2_Value, sizeof(ADC2_Value));
//	 }
// }
		
		  //ADC2的 缓冲区2
		 
//		 if(buf3_ready)
//  { 
//		  
//		 if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED ) 
//		 {
////			 count++;
////    usb_tx_done=0;
//		  buf3_ready=0;
//		  CDC_Transmit_HS((uint8_t*)ADC2_Value1, sizeof(ADC2_Value1));
//		 }
//	 }
		
	 
//	 		 	 //ADC3的 缓冲区1
//	 			if(buf4_ready)
//  { 
//		  
//		 if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED ) 
//		 {
////			 count++;
////    usb_tx_done=0;
//		  buf4_ready=0;
//		  CDC_Transmit_HS((uint8_t*)ADC3_Value, sizeof(ADC3_Value));
//		 }
//	 }
		
		  //ADC3的 缓冲区2
		 
//		 if(buf5_ready)
//  { 
//		  
//		 if(hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED ) 
//		 {
////			 count++;
////    usb_tx_done=0;
//		  buf5_ready=0;
//		  CDC_Transmit_HS((uint8_t*)ADC3_Value1, sizeof(ADC3_Value1));
//		 }
//	 }
//	 
		//  数据发送代码    增加判断上一次是否发送完成
		
//		if (buf0_ready && hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED) 
//	{
//    if (CDC_Transmit_HS((uint8_t*)ADC_Value, sizeof(ADC_Value)) == USBD_OK)
//			{
//        buf0_ready = 0;
//      }
//  }

//   if (buf1_ready && hUsbDeviceHS.dev_state == USBD_STATE_CONFIGURED) 
//		 {
//    if (CDC_Transmit_HS((uint8_t*)ADC_Value1, sizeof(ADC_Value1)) == USBD_OK) 
//			{
//        buf1_ready = 0;
//       }
//     }

		
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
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
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  while(!__HAL_PWR_GET_FLAG(PWR_FLAG_VOSRDY)) {}

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 2;
  RCC_OscInitStruct.PLL.PLLN = 12;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 3;
  RCC_OscInitStruct.PLL.PLLR = 2;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLL1VCIRANGE_3;
  RCC_OscInitStruct.PLL.PLLVCOSEL = RCC_PLL1VCOMEDIUM;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Peripherals Common Clock Configuration
  * @retval None
  */
void PeriphCommonClock_Config(void)
{
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Initializes the peripherals clock
  */
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInitStruct.PLL2.PLL2M = 2;
  PeriphClkInitStruct.PLL2.PLL2N = 12;
  PeriphClkInitStruct.PLL2.PLL2P = 2;
  PeriphClkInitStruct.PLL2.PLL2Q = 2;
  PeriphClkInitStruct.PLL2.PLL2R = 2;
  PeriphClkInitStruct.PLL2.PLL2RGE = RCC_PLL2VCIRANGE_3;
  PeriphClkInitStruct.PLL2.PLL2VCOSEL = RCC_PLL2VCOMEDIUM;
  PeriphClkInitStruct.PLL2.PLL2FRACN = 0;
  PeriphClkInitStruct.AdcClockSelection = RCC_ADCCLKSOURCE_PLL2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void Cache_Enable(void)
{
    SCB_EnableICache();//ʹ��I-Cache
    SCB_EnableDCache();//ʹ��D-Cache   
	SCB->CACR|=1<<2;   //ǿ��D-Cache͸д,�粻����,ʵ��ʹ���п���������������	
}
/* USER CODE END 4 */

 /* MPU Configuration */

void MPU_Config(void)
{
  MPU_Region_InitTypeDef MPU_InitStruct = {0};

  /* Disables the MPU */
  HAL_MPU_Disable();

  /** Initializes and configures the Region and the memory to be protected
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
