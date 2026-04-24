#include "hal.h"
#include <stdio.h>

#define MAX_DEVICES 100
device_read_t device_table[MAX_DEVICES];

/**
 * @brief Initialize a GPIO pin by setting its direction bit in the shadow register.
 *
 * The direction bit for a given pin is stored in the upper nibble of the shadow
 * register at bit position (offset + 4). offset is expected to be in [0, 3].
 *
 * @param pin    Index into device_table. Must be in [0, MAX_DEVICES).
 * @param dir    Desired GPIO direction (input/output).
 * @param offset Bit offset within the nibble [0, 3].
 *
 * @return HAL_OK on success, HAL_ERROR on invalid arguments.
 */

#define MAX_DEVICES 100

device_read_t device_table[MAX_DEVICES];

hal_status_t hal_gpio_init(uint8_t pin, hal_gpio_dir_t dir, size_t offset){
    if (pin >= MAX_DEVICES || offset > 3) {
        return HAL_ERROR;
    }

    uint8_t* device_reg = device_table[pin].shadow;
    if (device_reg == NULL) {
        return HAL_ERROR;
    }

    device_table[pin].io = dir;

    // set or clear the direction bit in the upper nibble of the shadow register.
    uint8_t bit = (uint8_t)(1U << (offset + 4));
    if (dir == HAL_GPIO_OUTPUT) {
        *device_reg |= bit;
    } else {
        *device_reg &= ~bit;
    }

    return HAL_OK;

}