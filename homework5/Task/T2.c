//T2-function:duoji angle control
#include "T2.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os2.h"

extern osThreadId_t T2Handle;
extern TIM_HandleTypeDef htim2;

extern volatile uint8_t  gimbal_state;
extern volatile uint16_t adc_angle;
extern volatile uint16_t vofa_angle;
extern volatile uint16_t angle;

void t2(void *argument)
{
  uint16_t purpose_angle;
  TickType_t lastWakeTime=xTaskGetTickCount();
	while(1)
  {
    switch (gimbal_state)
    {
			case 1: purpose_angle=90;break;  //1:middle,90
      case 2: purpose_angle=adc_angle;break;  //2:hand control,adc_angle
      case 3: purpose_angle=vofa_angle;break;  //3:shangweiji,vofa_angle
      default: purpose_angle=90;break;
    }

    if(angle<purpose_angle)
    {
			angle+=(purpose_angle-angle>2)? 2:purpose_angle-angle;  //+2 or +chazhi
    }
		else if(angle>purpose_angle)
    {
			angle-=(angle-purpose_angle>2)? 2:angle-purpose_angle;
    }
		//CCR=500+2000*angle/180
    __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,500+2000*(uint32_t)angle/180);
		
		vTaskDelayUntil(&lastWakeTime,20); //duoji 50hz-->0.02s=20ms
  }
}