#include "stm32h723xx.h"

void SystemInit(void) {}
void ExitRun0Mode(void) {}

void delay(volatile uint32_t count) {
    while (count--);
}

int main(void) {
    // Enable GPIOB clock
    RCC->AHB4ENR |= RCC_AHB4ENR_GPIOBEN;

    // Enable GPIOE clock
    RCC->AHB4ENR |= RCC_AHB4ENR_GPIOEEN;

    // Clear bits [1:0] for PB0 (GREEN LED)     01: General purpose output mode
    GPIOB->MODER &= ~(0x00000003U); // 0011
    GPIOB->MODER |=  (0x00000001U); // 0001

    // Clear bits [3:2] PE1 (YELLOW LED)    01: General purpose output mode
    GPIOE->MODER &= ~(0x0000000CU); // 1100
    GPIOE->MODER |= (0x00000004U);  // 0100

    // Clear bits [29:28] for PB14 (RED LED)
    GPIOB->MODER &= ~(0x30000000U); // 0011
    GPIOB->MODER |= (0x10000000U);  // 0001

    while (1) {
        GPIOB->ODR ^= (0x00000001U);  // toggle PB0
        delay(5000000);

        GPIOE->ODR ^= (0x00000002U); // toggle PE1 0010
        delay(5000000);

        GPIOB->ODR ^= (0x00004000U); // toggle PB14
        delay(5000000);

    }
}