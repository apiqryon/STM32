#include "stm32f4xx.h"

/* Rough busy-wait delay for the 16 MHz reset clock */
void delay_ms(uint32_t ms) {
    volatile uint32_t count = ms * 1600U;
    while (count > 0U) {
        count--;
    }
}

int main(void) {
    RCC->AHB1ENR |= (1U << 0);        /* turn on GPIOA clock */

    GPIOA->MODER &= ~(3U << 10);      /* clear PA5 mode bits */
    GPIOA->MODER |=  (1U << 10);      /* PA5 = output */
    GPIOA->OTYPER &= ~(1U << 5);      /* push-pull */
    GPIOA->PUPDR &= ~(3U << 10);      /* no pull-up/down */

    while (1) {
        GPIOA->BSRR = (1U << 5);      /* LED on */
        delay_ms(500U);
        GPIOA->BSRR = (1U << 21);     /* LED off */
        delay_ms(500U);
    }
}
