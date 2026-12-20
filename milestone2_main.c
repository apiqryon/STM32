#include "stm32f4xx.h"

static void usart2_init(void) {
    RCC->AHB1ENR |= (1U << 0);                      /* GPIOA clock */
    RCC->APB1ENR |= (1U << 17);                     /* USART2 clock */

    GPIOA->MODER &= ~((3U << 4) | (3U << 6));
    GPIOA->MODER |=  ((2U << 4) | (2U << 6));       /* PA2, PA3 = alternate function */
    GPIOA->AFR[0] &= ~((0xFU << 8) | (0xFU << 12));
    GPIOA->AFR[0] |=  ((7U << 8) | (7U << 12));     /* AF7 = USART2 */

    USART2->BRR = 0x0683U;                          /* 9600 baud at 16 MHz */
    USART2->CR1 = (1U << 3) | (1U << 2);            /* TE, RE */
    USART2->CR1 |= (1U << 13);                      /* UE */
}

static void button_init(void) {
    RCC->AHB1ENR |= (1U << 2);                      /* GPIOC clock */
    GPIOC->MODER &= ~(3U << 26);                    /* PC13 = input */
    GPIOC->PUPDR &= ~(3U << 26);
    GPIOC->PUPDR |=  (1U << 26);                    /* pull-up */
}

static void uart_print(const char *s) {
    while (*s != '\0') {
        while ((USART2->SR & (1U << 7)) == 0U) { }  /* wait for TXE */
        USART2->DR = (uint8_t)*s++;
    }
}

int main(void) {
    uint32_t previous = 1U;                         /* 1 = released */

    usart2_init();
    button_init();
    uart_print("\r\n[SYSTEM] Milestone 2 ready.\r\n");

    while (1) {
        uint32_t current = (GPIOC->IDR >> 13) & 1U;

        if (current != previous) {
            if (current == 0U) {                    /* pressed */
                uart_print("EVENT: Button Pressed!\r\n");
            }
            for (volatile uint32_t i = 0U; i < 100000U; i++) { }  /* debounce */
            previous = current;
        }
    }
}
