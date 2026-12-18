#ifndef STM32F103_H
#define STM32F103_H

#include <stdint.h>

#define PERIPH_BASE        0x40000000UL
#define APB2PERIPH_BASE    (PERIPH_BASE + 0x10000UL)
#define AHBPERIPH_BASE     (PERIPH_BASE + 0x20000UL)

#define TIM4_BASE          (PERIPH_BASE + 0x0800UL)
#define GPIOA_BASE         (APB2PERIPH_BASE + 0x0800UL)
#define GPIOB_BASE         (APB2PERIPH_BASE + 0x0C00UL)
#define GPIOC_BASE         (APB2PERIPH_BASE + 0x1000UL)
#define SPI1_BASE          (APB2PERIPH_BASE + 0x3000UL)
#define RCC_BASE           (AHBPERIPH_BASE + 0x1000UL)
#define FLASH_R_BASE       (AHBPERIPH_BASE + 0x2000UL)

#define SYST_CSR           (*(volatile uint32_t *)0xE000E010UL)
#define SYST_RVR           (*(volatile uint32_t *)0xE000E014UL)
#define SYST_CVR           (*(volatile uint32_t *)0xE000E018UL)

typedef struct {
    volatile uint32_t CRL;
    volatile uint32_t CRH;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t BRR;
    volatile uint32_t LCKR;
} GPIO_TypeDef;

typedef struct {
    volatile uint32_t CR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t APB2RSTR;
    volatile uint32_t APB1RSTR;
    volatile uint32_t AHBENR;
    volatile uint32_t APB2ENR;
    volatile uint32_t APB1ENR;
} RCC_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SR;
    volatile uint32_t DR;
} SPI_TypeDef;

typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t SMCR;
    volatile uint32_t DIER;
    volatile uint32_t SR;
    volatile uint32_t EGR;
    volatile uint32_t CCMR1;
    volatile uint32_t CCMR2;
    volatile uint32_t CCER;
    volatile uint32_t CNT;
    volatile uint32_t PSC;
    volatile uint32_t ARR;
    uint32_t RESERVED0;
    volatile uint32_t CCR1;
} TIM_TypeDef;

#define GPIOA              ((GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB              ((GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC              ((GPIO_TypeDef *)GPIOC_BASE)
#define SPI1               ((SPI_TypeDef *)SPI1_BASE)
#define TIM4               ((TIM_TypeDef *)TIM4_BASE)
#define RCC                ((RCC_TypeDef *)RCC_BASE)
#define FLASH_ACR          (*(volatile uint32_t *)FLASH_R_BASE)

#define RCC_APB2ENR_IOPAEN (1UL << 2)
#define RCC_APB2ENR_IOPBEN (1UL << 3)
#define RCC_APB2ENR_IOPCEN (1UL << 4)
#define RCC_APB2ENR_SPI1EN (1UL << 12)
#define RCC_APB1ENR_TIM4EN (1UL << 2)

/* CRL/CRH: MODE[1:0] + CNF[1:0] */
#define GPIO_MODE_OUT_2MHZ 0x2UL
#define GPIO_MODE_OUT_50MHZ 0x3UL
#define GPIO_MODE_AF_50MHZ  0xBUL

#define SPI_CR1_MSTR       (1UL << 2)
#define SPI_CR1_BR_DIV16   (3UL << 3)
#define SPI_CR1_SPE        (1UL << 6)
#define SPI_CR1_SSI        (1UL << 8)
#define SPI_CR1_SSM        (1UL << 9)
#define SPI_CR1_DFF        (1UL << 11)
#define SPI_SR_RXNE        (1UL << 0)
#define SPI_SR_TXE         (1UL << 1)
#define SPI_SR_BSY         (1UL << 7)

#endif
