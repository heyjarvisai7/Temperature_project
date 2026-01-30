#ifndef DS18B20_TEMPRE_H
#define DS18B20_TEMPRE_H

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

#define ONEWIRE_PIN  15
static uint32_t ow_pin;

static void log_init(void);
static void ow_low(void);
static void ow_release(void);
void onewire_init(uint32_t pin);
bool onewire_reset(void);
void onewire_write_bit(uint8_t bit);
uint8_t onewire_read_bit(void);
void onewire_write_byte(uint8_t byte);
uint8_t onewire_read_byte(void);
void ds18b20_start(void);
float ds18b20_read_temp(void);


#endif