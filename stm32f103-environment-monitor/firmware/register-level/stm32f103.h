#ifndef STM32F103_H
#define STM32F103_H

#include <stdint.h>

/* ---------- One clock value for the whole project ---------- */
#define CPU_MHZ 8U

/* ---------- Helper: access a register by address ---------- */
#define REG32(addr) (*(volatile uint32_t *)(addr))

/* ---------- RCC (clock control) ---------- */
#define RCC_BASE     0x40021000UL
#define RCC_APB2ENR  REG32(RCC_BASE + 0x18UL)
#define RCC_APB1ENR  REG32(RCC_BASE + 0x1CUL)

#define RCC_APB2ENR_IOPAEN  (1UL << 2)
#define RCC_APB2ENR_IOPBEN  (1UL << 3)
#define RCC_APB2ENR_IOPCEN  (1UL << 4)
#define RCC_APB1ENR_TIM2EN  (1UL << 0)
#define RCC_APB1ENR_I2C1EN  (1UL << 21)

/* ---------- GPIO ---------- */
#define GPIOA_BASE   0x40010800UL
#define GPIOB_BASE   0x40010C00UL
#define GPIOC_BASE   0x40011000UL

#define GPIOA_CRL    REG32(GPIOA_BASE + 0x00UL)
#define GPIOA_CRH    REG32(GPIOA_BASE + 0x04UL)
#define GPIOA_IDR    REG32(GPIOA_BASE + 0x08UL)
#define GPIOA_ODR    REG32(GPIOA_BASE + 0x0CUL)
#define GPIOA_BSRR   REG32(GPIOA_BASE + 0x10UL)

#define GPIOB_CRL    REG32(GPIOB_BASE + 0x00UL)
#define GPIOB_CRH    REG32(GPIOB_BASE + 0x04UL)
#define GPIOB_IDR    REG32(GPIOB_BASE + 0x08UL)
#define GPIOB_ODR    REG32(GPIOB_BASE + 0x0CUL)
#define GPIOB_BSRR   REG32(GPIOB_BASE + 0x10UL)

#define GPIOC_CRL    REG32(GPIOC_BASE + 0x00UL)
#define GPIOC_CRH    REG32(GPIOC_BASE + 0x04UL)
#define GPIOC_IDR    REG32(GPIOC_BASE + 0x08UL)
#define GPIOC_ODR    REG32(GPIOC_BASE + 0x0CUL)
#define GPIOC_BSRR   REG32(GPIOC_BASE + 0x10UL)

/* ---------- TIM2 ---------- */
#define TIM2_BASE    0x40000000UL
#define TIM2_CR1     REG32(TIM2_BASE + 0x00UL)
#define TIM2_EGR     REG32(TIM2_BASE + 0x14UL)
#define TIM2_CNT     REG32(TIM2_BASE + 0x24UL)
#define TIM2_PSC     REG32(TIM2_BASE + 0x28UL)
#define TIM2_ARR     REG32(TIM2_BASE + 0x2CUL)

#define TIM_CR1_CEN  (1UL << 0)
#define TIM_EGR_UG   (1UL << 0)

/* ---------- I2C1 ---------- */
#define I2C1_BASE    0x40005400UL
#define I2C1_CR1     REG32(I2C1_BASE + 0x00UL)
#define I2C1_CR2     REG32(I2C1_BASE + 0x04UL)
#define I2C1_DR      REG32(I2C1_BASE + 0x10UL)
#define I2C1_SR1     REG32(I2C1_BASE + 0x14UL)
#define I2C1_SR2     REG32(I2C1_BASE + 0x18UL)
#define I2C1_CCR     REG32(I2C1_BASE + 0x1CUL)
#define I2C1_TRISE   REG32(I2C1_BASE + 0x20UL)

#endif /* STM32F103_H */
