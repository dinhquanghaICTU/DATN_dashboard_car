#ifndef __APPCONFIG_H__
#define __APPCONFIG_H__

#define PIN_SPEED_SENSOR        23  // BCM GPIO 23 -> Chan vat ly 16 (Raspberry Pi 4B)
#define LM393_HOLES_PER_REV     20
#define SPEED_CALC_INTERVAL_MS  20
#define SPEED_RENDER_INTERVAL_US 50000
#define SPEED_ZERO_TIMEOUT_MS   350
#define SPEED_MIN_PULSE_US      2500
#define SPEED_REALISTIC_SCALE   55.0f

#define PIN_MOTOR_IN1       20      // BCM GPIO 20 -> Chan vat ly 38
#define PIN_MOTOR_IN2       21      // BCM GPIO 21 -> Chan vat ly 40
#define PIN_MOTOR_ENA       13      // BCM GPIO 13 (PWM1) -> Chan vat ly 33

#define PIN_MOTOR_IN3       24      // BCM GPIO 24 -> Chan vat ly 18
#define PIN_MOTOR_IN4       25      // BCM GPIO 25 -> Chan vat ly 22
#define PIN_MOTOR_ENB       12      // BCM GPIO 12 (PWM0) -> Chan vat ly 32

#define MOTOR_PWM_FREQ      1000
#define MOTOR_DEFAULT_SPEED 70
#define MOTOR_LEFT_INVERTED  0
#define MOTOR_RIGHT_INVERTED 0
#define MOTOR_LEFT_TRIM_PERCENT  100
#define MOTOR_RIGHT_TRIM_PERCENT 100

#define PIN_LIGHT_LEFT          5       // BCM GPIO 5 -> Chan vat ly 29 (legacy)
#define PIN_LIGHT_RIGHT         6       // BCM GPIO 6 -> Chan vat ly 31 (legacy)
#define LIGHT_BLINK_INTERVAL_MS 500

// WS2812B RGB Strip via SPI0 MOSI (BCM GPIO 10 -> Chan vat ly 19)
// Pi 4B core_freq=500MHz, pigpio v79 chia theo 250MHz -> baud 1600000 = 3.2MHz thuc (chuan 800kHz WS2812B)
#define WS2812_SPI_CHANNEL      0
#define WS2812_SPI_BAUD         1600000
#define WS2812_LED_COUNT        4
#define WS2812_INTRO_FRAME_MS   120
#define WS2812_SIGNAL_STEP_MS   500

// Bo cuc 4 bong LED (0-based, 1 LED / den):
// LED 1 (idx 0): Sau ben trai  | LED 2 (idx 1): Sau ben phai
// LED 3 (idx 2): Truoc ben phai | LED 4 (idx 3): Truoc ben trai
#define LED_RL                  0
#define LED_RR                  1
#define LED_FR                  2
#define LED_FL                  3

#define BMP280_I2C_BUS          1   // I2C1: SDA = GPIO 2 (Chan vat ly 3), SCL = GPIO 3 (Chan vat ly 5)
#define BMP280_I2C_ADDR         0x76
#define BMP280_I2C_ADDR_ALT     0x77
#define TEMP_READ_INTERVAL_MS   1000

#endif
