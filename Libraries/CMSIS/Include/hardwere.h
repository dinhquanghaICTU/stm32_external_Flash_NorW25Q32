#ifndef HARDWARE_H
#define HARDWARE_H

#include <stdint.h>

#define FLASH_STRING_LEN      (sizeof(FLASH_STRING) - 1U)
#define FLASH_TARGET_ADDR     0x000000U

#define PERIPH_BASE           0x40000000U
#define APB2PERIPH_BASE       (PERIPH_BASE + 0x10000U)
#define AHBPERIPH_BASE        (PERIPH_BASE + 0x20000U)

#define RCC_BASE              (AHBPERIPH_BASE + 0x1000U)
#define RCC_APB2ENR           (*(volatile uint32_t *)(RCC_BASE + 0x18U))
#define RCC_APB2ENR_AFIOEN    (1U << 0)
#define RCC_APB2ENR_IOPAEN    (1U << 2)
#define RCC_APB2ENR_IOPBEN    (1U << 3)
#define RCC_APB2ENR_SPI1EN    (1U << 12)

#define GPIOA_BASE            (APB2PERIPH_BASE + 0x0800U)
#define GPIOB_BASE            (APB2PERIPH_BASE + 0x0C00U)
#define GPIO_CRL(port)        (*(volatile uint32_t *)((port) + 0x00U))
#define GPIO_CRH(port)        (*(volatile uint32_t *)((port) + 0x04U))
#define GPIO_ODR(port)        (*(volatile uint32_t *)((port) + 0x0CU))
#define GPIO_BSRR(port)       (*(volatile uint32_t *)((port) + 0x10U))
#define GPIO_BRR(port)        (*(volatile uint32_t *)((port) + 0x14U))

#define SPI1_BASE             (APB2PERIPH_BASE + 0x3000U)
#define SPI1_CR1              (*(volatile uint32_t *)(SPI1_BASE + 0x00U))
#define SPI1_CR2              (*(volatile uint32_t *)(SPI1_BASE + 0x04U))
#define SPI1_SR               (*(volatile uint32_t *)(SPI1_BASE + 0x08U))
#define SPI1_DR               (*(volatile uint32_t *)(SPI1_BASE + 0x0CU))

#define SPI_CR1_SPE           (1U << 6)
#define SPI_CR1_MSTR          (1U << 2)
#define SPI_CR1_SSI           (1U << 8)
#define SPI_CR1_SSM           (1U << 9)
#define SPI_CR1_BR_DIV16      (0x3U << 3)

#define SPI_SR_RXNE           (1U << 0)
#define SPI_SR_TXE            (1U << 1)
#define SPI_SR_BSY            (1U << 7)

#define FLASH_CMD_WRITE_ENABLE   0x06U
#define FLASH_CMD_PAGE_PROGRAM   0x02U
#define FLASH_CMD_READ_STATUS    0x05U
#define FLASH_CMD_READ_DATA      0x03U
#define FLASH_CMD_SECTOR_ERASE   0x20U
#define FLASH_STATUS_WIP         (1U << 0)

#define FLASH_CS_PORT         GPIOB_BASE
#define FLASH_CS_PIN          6U
#define FLASH_CS_LOW()        (GPIO_BRR(FLASH_CS_PORT)  = (1U << FLASH_CS_PIN))
#define FLASH_CS_HIGH()       (GPIO_BSRR(FLASH_CS_PORT) = (1U << FLASH_CS_PIN))



 void gpio_spi1_setup(void);
 void spi1_init(void);
 uint8_t spi1_xfer(uint8_t data);
 void flash_write_enable(void);
 uint8_t flash_read_status(void);
 void flash_wait_busy(void);
 void flash_sector_erase(uint32_t addr);
 void flash_page_program(uint32_t addr, const uint8_t *data, uint16_t len);
 void flash_read(uint32_t addr, uint8_t *dst, uint16_t len);

#endif
