#ifndef SERIAL_H
#define SERIAL_H

#include <stdint.h>

/* ============================================================
 * TEMEL BELLEK HARITASI
 * ============================================================ */
#define PERIPH_BASE      (0x40000000UL)
#define APB1PERIPH_BASE  (PERIPH_BASE)
#define AHB1PERIPH_BASE  (PERIPH_BASE + 0x00020000UL)

/* ============================================================
 * RCC (Reset and Clock Control)
 * ============================================================ */
#define RCC_BASE  (AHB1PERIPH_BASE + 0x3800UL)

typedef struct
{
  volatile uint32_t CR;
  volatile uint32_t PLLCFGR;
  volatile uint32_t CFGR;
  volatile uint32_t CIR;
  volatile uint32_t AHB1RSTR;
  volatile uint32_t AHB2RSTR;
  volatile uint32_t AHB3RSTR;
  uint32_t          RESERVED0;
  volatile uint32_t APB1RSTR;
  volatile uint32_t APB2RSTR;
  uint32_t          RESERVED1[2];
  volatile uint32_t AHB1ENR;
  volatile uint32_t AHB2ENR;
  volatile uint32_t AHB3ENR;
  uint32_t          RESERVED2;
  volatile uint32_t APB1ENR;
  volatile uint32_t APB2ENR;
} RCC_TypeDef;

#define RCC  ((RCC_TypeDef *) RCC_BASE)


#define RCC_AHB1ENR_GPIOAEN   (1UL << 0)
#define RCC_AHB1ENR_GPIODEN   (1UL << 3)


#define RCC_APB1ENR_USART2EN  (1UL << 17)


#define GPIOA_BASE  (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOD_BASE  (AHB1PERIPH_BASE + 0x0C00UL)

typedef struct
{
  volatile uint32_t MODER;
  volatile uint32_t OTYPER;
  volatile uint32_t OSPEEDR;
  volatile uint32_t PUPDR;
  volatile uint32_t IDR;
  volatile uint32_t ODR;
  volatile uint32_t BSRR;
  volatile uint32_t LCKR;
  volatile uint32_t AFR[2];
} GPIO_TypeDef;

#define GPIOA  ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOD  ((GPIO_TypeDef *) GPIOD_BASE)



#define USART2_BASE  (APB1PERIPH_BASE + 0x4400UL)

typedef struct
{
  volatile uint32_t SR;
  volatile uint32_t DR;
  volatile uint32_t BRR;
  volatile uint32_t CR1;
  volatile uint32_t CR2;
  volatile uint32_t CR3;
  volatile uint32_t GTPR;
} USART_TypeDef;

#define USART2  ((USART_TypeDef *) USART2_BASE)   /* DIKKAT: sonda ; YOK */


#define USART_CR1_UE  (1UL << 13)   /* USART Enable */
#define USART_CR1_TE  (1UL << 3)    /* Transmitter Enable */
#define USART_CR1_RE  (1UL << 2)    /* Receiver Enable */


#define USART_SR_TXE  (1UL << 7)    /* Transmit Data Register Empty */


#endif
