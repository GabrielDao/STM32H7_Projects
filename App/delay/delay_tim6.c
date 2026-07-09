#include "delay.h"
#include "stm32h723xx.h"

// TODO: update once SystemClock_Config() is finalized
// Currently assumes default reset state: HSI 64MHz, all bus prescalers /1,
// so PCLK1 = 64MHz, TIM6 clock = 64MHz (no APB1 doubling since prescaler = 1).
#define TIM6_CLK_HZ     64000000U
#define TIM6_PRESCALER_1US  (TIM6_CLK_HZ / 1000000U - 1U)

void delay_init(void){

}

void delay_us(uint16_t us){

}

void delay_ms(uint16_t ms){

}

