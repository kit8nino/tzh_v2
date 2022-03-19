#include "main.h"
#include "delay10us.h"
#include "freertos.h"
#include "task.h"


#define DelayCOUNT	10

static struct
            {
                TaskHandle_t        Message;
                uint32_t            Time;
			}
            delays100us[DelayCOUNT];

void TIM2_IRQHandler()
{
    if(TIM2->SR & TIM_SR_UIF)           // Проверяем, что это нас переполнение вызывало
    {
        TIM2->SR = ~TIM_SR_UIF;        //сбросить флаг


        uint8_t index;
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;



        TimeMs++;


        for(index=0; index < DelayCOUNT ;index++)
        {
            if(delays100us[index].Message == NULL) continue;

            if(delays100us[index].Time != 0)
            {
                delays100us[index].Time --;
            }
            else
            {
                vTaskNotifyGiveFromISR(delays100us[index].Message,&xHigherPriorityTaskWoken);
                delays100us[index].Message = NULL;
            }
        }
    }
}



uint32_t TimerSet(const uint32_t AddTimeMs)
{
    int32_t TimeMs_;

    taskENTER_CRITICAL();
    TimeMs_ = TimeMs;
    taskEXIT_CRITICAL();

    return TimeMs_ + AddTimeMs;
}


uint8_t TimerIsExpired(const uint32_t Timer)
{
    int32_t TimeMs_;

    taskENTER_CRITICAL();
    TimeMs_ = TimeMs;
    taskEXIT_CRITICAL();


    return ((TimeMs_ - Timer) < (1UL << 31));
}


uint32_t TimerRemainingMs(const uint32_t Timer)
{
    int32_t TimeMs_;

    taskENTER_CRITICAL();
    TimeMs_ = TimeMs;
    taskEXIT_CRITICAL();


    if ((TimeMs_ - Timer) > (1UL << 31))
    {
        return (Timer - TimeMs_);
    }
    else
    {
        return 0;
    }
}




uint32_t TimerPassMs(const uint32_t Timer)
{
    int32_t TimeMs_;

    taskENTER_CRITICAL();
    TimeMs_ = TimeMs;
    taskEXIT_CRITICAL();

    return (TimeMs_ - Timer);
}




void Delay_100usInit(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;    // Тактирование на таймер 6

    TIM2->PSC = 63;
    TIM2->ARR = 60;


    TIM2->CR1   |= TIM_CR1_ARPE | TIM_CR1_URS | TIM_CR1_CEN;
    TIM2->DIER  |= TIM_DIER_UIE;

    NVIC_SetPriority(TIM2_IRQn,14);
    NVIC_EnableIRQ(TIM2_IRQn);

// Flush all Delays
    uint8_t index;
    for(index=0; index < DelayCOUNT; index++)
    {
        delays100us[index].Message = NULL;
        delays100us[index].Time = 0;
    }

}



uint8_t Delay_100us(uint16_t Time)

{
uint8_t		index = 0;
uint8_t        out=0;
TaskHandle_t xMessage;

xMessage = xTaskGetCurrentTaskHandle();

    taskENTER_CRITICAL();
    for(index=0; index < DelayCOUNT; ++index)
        {
        if (delays100us[index].Message == NULL)
            {
            delays100us[index].Message = xMessage;
            delays100us[index].Time = Time;
            out = 1;
            break;
            }
        }
    taskEXIT_CRITICAL();


    if(out)
    {
        return ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    }
    else
    {
        return out;
    }
}
