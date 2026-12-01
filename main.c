#include <stdio.h>
#include <stdint.h>
#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "hardware/pwm.h"
#include "headers/gpio.h"
#include "hardware/i2c.h"

#define UART_ID uart1
#define BAUD_RATE 115200


uint8_t crc_8(uint8_t *frames, char size);
void init();

void init()
{
    stdio_init_all();
    uart_init(UART_ID, BAUD_RATE);
    i2c_init(OLED_I2C, 100000);

    gpio_set_function(I2C1_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C1_SCL, GPIO_FUNC_I2C);

    gpio_pull_up(I2C1_SDA);
    gpio_pull_up(I2C1_SCL);

    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    gpio_set_function(MOTOR1_IN1, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR1_IN2, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR2_IN1, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR2_IN2, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR3_IN1, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR3_IN2, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR4_IN1, GPIO_FUNC_PWM);
    gpio_set_function(MOTOR4_IN2, GPIO_FUNC_PWM);

    uint8_t slice0 = pwm_gpio_to_slice_num(MOTOR1_IN1);
    uint8_t slice1 = pwm_gpio_to_slice_num(MOTOR2_IN1);
    uint8_t slice2 = pwm_gpio_to_slice_num(MOTOR3_IN1);
    uint8_t slice3 = pwm_gpio_to_slice_num(MOTOR4_IN1);

    pwm_set_clkdiv(slice0, 6.25f);
    pwm_set_wrap(slice0, 999);
    pwm_set_clkdiv(slice1, 6.25f);
    pwm_set_wrap(slice1, 999);
    pwm_set_clkdiv(slice2, 6.25f);
    pwm_set_wrap(slice2, 999);
    pwm_set_clkdiv(slice3, 6.25f);
    pwm_set_wrap(slice3, 999);

    pwm_set_gpio_level(MOTOR1_IN1, 0);
    pwm_set_gpio_level(MOTOR1_IN2, 0);

    pwm_set_enabled(slice0, true);
    pwm_set_enabled(slice1, true);
    pwm_set_enabled(slice2, true);
    pwm_set_enabled(slice3, true);
}



int main()
{
    init();
}