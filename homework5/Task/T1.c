//T1-function:read ADC & button
#include "T1.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os2.h"

extern osThreadId_t T1Handle;
extern TIM_HandleTypeDef htim2;
extern ADC_HandleTypeDef hadc1;

extern volatile uint8_t  gimbal_state;
extern volatile uint16_t adc_angle;
extern volatile uint16_t adc;

void t1(void *argument)
{
	uint8_t button_last=GPIO_PIN_SET;
  uint32_t noshake_time= 0;
  uint32_t adc_time = 0;
  TickType_t lastWakeTime=xTaskGetTickCount();
	
  while(1)
  {
    uint32_t now=HAL_GetTick();
		//ADC
    if(now-adc_time>=20) //each 20ms adjust angle
    {
      adc_time=now;
      HAL_ADC_Start(&hadc1);
      if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
      {
        adc=(uint16_t)HAL_ADC_GetValue(&hadc1);
        adc_angle=(uint16_t)(180*(uint32_t)adc/4095); //adc-->angle
      }
		}
		//button
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12)!=button_last)
    {
      button_last=HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12);
      noshake_time=now;
    }
    if((now-noshake_time>=20)&&(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12)==GPIO_PIN_RESET)) //20ms no shake
    {
			switch(gimbal_state)
      {
        case 1: gimbal_state=2;break;  //1-->2
        case 2: gimbal_state=3;break;  //2-->3
        case 3: gimbal_state=1;break;  //3-->1
        default: gimbal_state=1;break;  //false -->1 
      }
    }
		vTaskDelayUntil(&lastWakeTime,5); 
  }
}