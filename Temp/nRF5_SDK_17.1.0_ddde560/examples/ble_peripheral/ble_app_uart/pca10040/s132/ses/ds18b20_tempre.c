
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "nrf.h"
#include "nrf_gpio.h"
#include "nrf_delay.h"
#include "nrfx_gpiote.h"
#include "nrf_log.h"
#include "nrf_log_ctrl.h"
#include "nrf_log_default_backends.h"
#include "nrf_sdh.h"
#include "nrfx_uart.h"
#include "app_error.h"
#include "ds18b20_tempre.h"


static void log_init(void)
{
    ret_code_t err_code = NRF_LOG_INIT(NULL);
    APP_ERROR_CHECK(err_code);

    NRF_LOG_DEFAULT_BACKENDS_INIT();
}


static void ow_low(void)
{
    nrf_gpio_cfg_output(ow_pin);
    nrf_gpio_pin_clear(ow_pin);
}

static void ow_release(void)
{
    nrf_gpio_cfg_input(ow_pin, NRF_GPIO_PIN_NOPULL); // external pull-up
}

void onewire_init(uint32_t pin)
{
    ow_pin = pin;
    ow_release();
}

/* Reset pulse, returns true if device present */
bool onewire_reset(void)
{
    bool presence;

    ow_low();
    nrf_delay_us(480);

    ow_release();
    nrf_delay_us(70);

    presence = !nrf_gpio_pin_read(ow_pin);

    nrf_delay_us(410);
    return presence;
}

void onewire_write_bit(uint8_t bit)
{
    if (bit)
    {
        ow_low();
        nrf_delay_us(6);
        ow_release();
        nrf_delay_us(64);
    }
    else
    {
        ow_low();
        nrf_delay_us(60);
        ow_release();
        nrf_delay_us(10);
    }
}

uint8_t onewire_read_bit(void)
{
    uint8_t bit;

    ow_low();
    nrf_delay_us(6);
    ow_release();
    nrf_delay_us(9);

    bit = nrf_gpio_pin_read(ow_pin);

    nrf_delay_us(55);
    return bit;
}

void onewire_write_byte(uint8_t byte)
{
    for (int i = 0; i < 8; i++)
    {
        onewire_write_bit(byte & 0x01);
        byte >>= 1;
    }
}

uint8_t onewire_read_byte(void)
{
    uint8_t byte = 0;

    for (int i = 0; i < 8; i++)
    {
        if (onewire_read_bit())
            byte |= (1 << i);
    }
    return byte;
}

void ds18b20_start(void)
{
    onewire_reset();
    onewire_write_byte(0xCC); // Skip ROM
    onewire_write_byte(0x44); // Convert T
}

float ds18b20_read_temp(void)
{
    uint8_t lsb, msb;
    int16_t raw;

    onewire_reset();
    onewire_write_byte(0xCC); // Skip ROM
    onewire_write_byte(0xBE); // Read Scratchpad

    lsb = onewire_read_byte();
    msb = onewire_read_byte();

    raw = (msb << 8) | lsb;
    return (float)raw / 16.0;
}
