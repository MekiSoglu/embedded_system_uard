

#include <stdint.h>
#include "serial.h"

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif

#define LED_PIN_GREEN   12   /* PD12 */
#define PUSH_BUTTON     0    /* PA0 */
#define USART2_TX_PIN   2    /* PA2 */
#define USART2_RX_PIN   3    /* PA3 */


void sleep(volatile uint32_t sayac)
{
    while (sayac > 0) {
        sayac--;
    }
}


void usart2_gonder_karakter(char c)
{
    while (!(USART2->SR & USART_SR_TXE)) {

    }
    USART2->DR = c;
}


void usart2_gonder_metin(const char *metin)
{
    while (*metin != '\0') {
        usart2_gonder_karakter(*metin);
        metin++;
    }
}


uint8_t buton_yeni_basildi_mi(uint8_t *last_toggle)
{
    uint8_t toggle = (GPIOA->IDR & (1UL << PUSH_BUTTON)) ? 1 : 0;
    uint8_t yeni_basildi = (toggle == 1 && *last_toggle == 0);
    *last_toggle = toggle;
    return yeni_basildi;
}

int main(void)
{

    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;    /* LED  GPIOD */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;    /* Buton + UART  GPIOA */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;   /* USART2 */

    //led clear and set(output 01)
    GPIOD->MODER &= ~(0b11UL << (LED_PIN_GREEN * 2));
    GPIOD->MODER |=  (0b01UL << (LED_PIN_GREEN * 2));


    // button clear and set(input 00)
    GPIOA->MODER &= ~(0b11UL << (PUSH_BUTTON * 2));
    GPIOA->PUPDR &= ~(0b11UL << (PUSH_BUTTON * 2));
    GPIOA->PUPDR |=  (0b10UL << (PUSH_BUTTON * 2));

    //USART2 clear and set(alternative function)
    GPIOA->MODER &= ~(0b11UL << (USART2_TX_PIN * 2));
    GPIOA->MODER |=  (0b10UL << (USART2_TX_PIN * 2));

    GPIOA->MODER &= ~(0b11UL << (USART2_RX_PIN * 2));
    GPIOA->MODER |=  (0b10UL << (USART2_RX_PIN * 2));

    /* AF7 (USART2)  -- PA2 ve PA3, ikisi de AFR[0] */
    GPIOA->AFR[0] &= ~(0xFUL << (USART2_TX_PIN * 4));
    GPIOA->AFR[0] |=  (0x7UL << (USART2_TX_PIN * 4));

    GPIOA->AFR[0] &= ~(0xFUL << (USART2_RX_PIN * 4));
    GPIOA->AFR[0] |=  (0x7UL << (USART2_RX_PIN * 4));


    USART2->BRR = 1667;

    USART2->CR1 |= USART_CR1_UE;   /* USART open */
    USART2->CR1 |= USART_CR1_TE;   /*sender */
    USART2->CR1 |= USART_CR1_RE;   /* revice) */


    uint8_t last_toggle = 0;
    uint8_t key = 0;

    usart2_gonder_metin("Baslatildi.\r\n");


    for (;;)
    {
        if (buton_yeni_basildi_mi(&last_toggle)) {
            key = !key;

            if (key) {
                GPIOD->ODR |= (1UL << LED_PIN_GREEN);
                usart2_gonder_metin("LED yandi\r\n");
            } else {
                GPIOD->ODR &= ~(1UL << LED_PIN_GREEN);
                usart2_gonder_metin("LED sondu\r\n");
            }
        }
    }
}
