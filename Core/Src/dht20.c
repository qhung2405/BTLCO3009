/*
 * dht20.c
 *
 *  Created on: Dec 3, 2026
 *      Author: Admin
 */

#include "dht20.h"

extern I2C_HandleTypeDef hi2c1;

typedef enum {
    DHT20_STATE_TRIGGER = 0,
    DHT20_STATE_READ
} DHT20_State_t;

static DHT20_State_t dht20_state = DHT20_STATE_TRIGGER;
static float current_temp_c = 28.6f;
static float current_hum_rh = 45.0f;

void dht20_init(void) {
    uint8_t status = 0;
    uint8_t cmd_status = 0x71;

    HAL_Delay(100);
    if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, &cmd_status, 1, 20) == HAL_OK) {
        HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, &status, 1, 20);
    }
    dht20_state = DHT20_STATE_TRIGGER;
}

// Non-blocking read, call every >= 100ms
void dht20_task(void) {
    if (dht20_state == DHT20_STATE_TRIGGER) {
        uint8_t trigger_cmd[3] = {0xAC, 0x33, 0x00};
        if (HAL_I2C_Master_Transmit(&hi2c1, DHT20_I2C_ADDR, trigger_cmd, 3, 20) == HAL_OK) {
            dht20_state = DHT20_STATE_READ;
        }
    } else {
        uint8_t rx_buf[7] = {0};
        if (HAL_I2C_Master_Receive(&hi2c1, DHT20_I2C_ADDR, rx_buf, 7, 20) == HAL_OK) {
            // bit 7 == 0 means measurement ready
            if ((rx_buf[0] & 0x80) == 0) {
                uint32_t raw_hum = ((uint32_t)rx_buf[1] << 12) |
                                   ((uint32_t)rx_buf[2] << 4)  |
                                   ((uint32_t)(rx_buf[3] & 0xF0) >> 4);

                uint32_t raw_temp = (((uint32_t)(rx_buf[3] & 0x0F)) << 16) |
                                    ((uint32_t)rx_buf[4] << 8) |
                                    (uint32_t)rx_buf[5];

                current_hum_rh = ((float)raw_hum / 1048576.0f) * 100.0f;
                current_temp_c = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;
            }
        }
        dht20_state = DHT20_STATE_TRIGGER;
    }
}

float dht20_get_temperature(void) {
    return current_temp_c;
}

float dht20_get_humidity(void) {
    return current_hum_rh;
}
