#include <stdint.h>
#include "pico/stdlib.h"
#include <stdlib.h>
#include "hardware/pwm.h"
#include "headers/gpio.h"

int set_drivers(uint8_t engine0, uint8_t engine1)
{

    uint direction = (engine0 & (~(~0 >> 1))) && (engine1 & (~(~0 >> 1)));
    engine0 &= 0x7f;
    engine1 &= 0x7f;
    engine0 *= 10;
    engine1 *= 10;

    if (direction)
    {
        pwm_set_gpio_level(MOTOR1_IN1, 0);
        pwm_set_gpio_level(MOTOR1_IN2, engine0);

        pwm_set_gpio_level(MOTOR2_IN1, 0);
        pwm_set_gpio_level(MOTOR2_IN2, engine0);

        pwm_set_gpio_level(MOTOR3_IN1, 0);
        pwm_set_gpio_level(MOTOR3_IN2, engine1);

        pwm_set_gpio_level(MOTOR4_IN1, 0);
        pwm_set_gpio_level(MOTOR4_IN2, engine1);
    }
    else
    {
        pwm_set_gpio_level(MOTOR1_IN1, engine0);
        pwm_set_gpio_level(MOTOR1_IN2, 0);

        pwm_set_gpio_level(MOTOR2_IN1, engine0);
        pwm_set_gpio_level(MOTOR2_IN2, 0);

        pwm_set_gpio_level(MOTOR3_IN1, engine1);
        pwm_set_gpio_level(MOTOR3_IN2, 0);

        pwm_set_gpio_level(MOTOR4_IN1, engine1);
        pwm_set_gpio_level(MOTOR4_IN2, 0);
    }
}