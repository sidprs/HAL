// hal_gpio.h  — platform-agnostic interface
#pragma once
#include <stdint.h>

typedef enum {
  HAL_GPIO_INPUT = 0,
  HAL_GPIO_OUTPUT = 1,
} hal_gpio_dir_t;

typedef enum {
  HAL_GPIO_LOW = 0,
  HAL_GPIO_HIGH = 1,
} hal_gpio_state_t;

typedef enum {
  HAL_OK = 0,
  HAL_ERROR = -1,
} hal_status_t;


typedef struct{
  uint8_t* shadow;
  hal_gpio_dir_t io;
}device_read_t;
// 0 0 0 0   | 0 0 0 0 
//    

hal_status_t hal_gpio_init(uint8_t pin, hal_gpio_dir_t dir);
hal_status_t hal_gpio_write(uint8_t pin, hal_gpio_state_t state);
hal_status_t hal_gpio_read(uint8_t pin, hal_gpio_state_t *out);
hal_status_t hal_gpio_deinit(uint8_t pin);
