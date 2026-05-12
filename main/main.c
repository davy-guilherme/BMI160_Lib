#include <stdio.h>
#include <stdint.h>
#include "driver/gpio.h"
#include "bmi160.h"

void app_main(void) {

    bmi160_config_t bmi_config = {
        .i2c_port = I2C_NUM_0,
        .sda = GPIO_NUM_21,
        .scl = GPIO_NUM_22,
        .clk_speed = 100000,
        .address = 0x69
    };

    bmi160_init(&bmi_config);

    int16_t ax, ay, az, gx, gy, gz;

    while (1) {
        // Lê os dados do acelerômetro
        bmi160_read_accel(&bmi_config, &ax, &ay, &az);

        // Lê os dados do giroscópio
        bmi160_read_gyro(&bmi_config, &gx, &gy, &gz);

        // Imprime ambos no terminal
        printf("ACCEL -> AX: %d | AY: %d | AZ: %d\n", ax, ay, az);
        printf("GYRO  -> GX: %d | GY: %d | GZ: %d\n", gx, gy, gz);
        printf("----------------------------------------\n");

        vTaskDelay(pdMS_TO_TICKS(500));
    }

}
