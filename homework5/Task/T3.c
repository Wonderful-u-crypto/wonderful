//T3-function:LED indication
#include "T3.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os2.h"

extern osThreadId_t T3Handle;

extern volatile uint8_t gimbal_state;

void t3(void *argument)
{
  uint8_t last_state=gimbal_state;
  uint32_t last_time=0;
  uint8_t    led_on = 1;
  TickType_t lastWakeTime=xTaskGetTickCount();

  while(1)
  {
    uint32_t now = HAL_GetTick();
    if (gimbal_state!=last_state)
    {
			last_state=gimbal_state;
			last_time=now;
    }

    switch(gimbal_state)
    {
			case 1:  //1hz-->T=1s=1000ms  T/2=500ms
				if(now-last_time>=500)
        {
					last_time=now;
          HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_5);
        }
        break;

      case 2:  //always
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
        break;

      case 3:  //5hz-->T=0.2s=200ms  T/2=100ms
				if(now-last_time>=100)
				{
					last_time=now;
					HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_5);
        }
        break;
			
			default:
				break;
	 }

   vTaskDelayUntil(&lastWakeTime,5);
  }
}