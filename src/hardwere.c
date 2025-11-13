#include "hardwere.h"

 void gpio_spi1_setup(void)
{

    GPIO_CRL(GPIOA_BASE) &= ~((0xFU << (5U * 4U)) | (0xFU << (6U * 4U)) | (0xFU << (7U * 4U)));
    GPIO_CRL(GPIOA_BASE) |=  ((0xBU << (5U * 4U)) | (0x4U << (6U * 4U)) | (0xBU << (7U * 4U)));


    GPIO_CRL(GPIOB_BASE) &= ~(0xFU << (FLASH_CS_PIN * 4U));
    GPIO_CRL(GPIOB_BASE) |=  (0x3U << (FLASH_CS_PIN * 4U));
    FLASH_CS_HIGH();
}

 void spi1_init(void)
{
    RCC_APB2ENR |= RCC_APB2ENR_AFIOEN | RCC_APB2ENR_IOPAEN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_SPI1EN;
    gpio_spi1_setup();

    SPI1_CR1 = SPI_CR1_MSTR | SPI_CR1_SSI | SPI_CR1_SSM | SPI_CR1_BR_DIV16;  /* mode 0 */
    SPI1_CR2 = 0;
    SPI1_CR1 |= SPI_CR1_SPE;
}

 uint8_t spi1_xfer(uint8_t data)
{
    while (!(SPI1_SR & SPI_SR_TXE)) {}
    SPI1_DR = data;
    while (!(SPI1_SR & SPI_SR_RXNE)) {}
    return (uint8_t)SPI1_DR;
}

 void flash_write_enable(void)
{
    FLASH_CS_LOW();
    spi1_xfer(FLASH_CMD_WRITE_ENABLE);
    FLASH_CS_HIGH();
}

 uint8_t flash_read_status(void)
{
    uint8_t status;
    FLASH_CS_LOW();
    spi1_xfer(FLASH_CMD_READ_STATUS);
    status = spi1_xfer(0xFFU);
    FLASH_CS_HIGH();
    return status;
}

 void flash_wait_busy(void)
{
    while (flash_read_status() & FLASH_STATUS_WIP) { /* spin */ }
}

 void flash_sector_erase(uint32_t addr)
{
    flash_write_enable();
    FLASH_CS_LOW();
    spi1_xfer(FLASH_CMD_SECTOR_ERASE);
    spi1_xfer((addr >> 16) & 0xFFU);
    spi1_xfer((addr >> 8)  & 0xFFU);
    spi1_xfer(addr & 0xFFU);
    FLASH_CS_HIGH();
    flash_wait_busy();
}

 void flash_page_program(uint32_t addr, const uint8_t *data, uint16_t len)
{
    flash_write_enable();

    FLASH_CS_LOW();
    spi1_xfer(FLASH_CMD_PAGE_PROGRAM);
    spi1_xfer((addr >> 16) & 0xFFU);
    spi1_xfer((addr >> 8)  & 0xFFU);
    spi1_xfer(addr & 0xFFU);

    for (uint16_t i = 0; i < len; ++i) {
        spi1_xfer(data[i]);
    }
    FLASH_CS_HIGH();
    flash_wait_busy();
}

 void flash_read(uint32_t addr, uint8_t *dst, uint16_t len)
{
    FLASH_CS_LOW();
    spi1_xfer(FLASH_CMD_READ_DATA);
    spi1_xfer((addr >> 16) & 0xFFU);
    spi1_xfer((addr >> 8)  & 0xFFU);
    spi1_xfer(addr & 0xFFU);

    for (uint16_t i = 0; i < len; ++i) {
        dst[i] = spi1_xfer(0xFFU);
    }
    FLASH_CS_HIGH();
}
