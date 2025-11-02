#include "u8g2_port.h"

#include "pico/stdlib.h"
#include "hardware/i2c.h"

#define SSD1306_SDA_PIN 14
#define SSD1306_SCL_PIN 15
#define SSD1306_I2C_INSTANCE i2c1
#define SSD1306_I2C_ADDRESS 0x3C
#define SSD1306_I2C_CLOCK 400

#define BUTTON_A_PIN 5
#define BUTTON_B_PIN 6

#include "joystick.h"

void input_init() {
    joystick_init();
    gpio_init(BUTTON_A_PIN);
    gpio_init(BUTTON_B_PIN);
    gpio_set_dir(BUTTON_A_PIN, GPIO_IN);
    gpio_set_dir(BUTTON_B_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_A_PIN);
    gpio_pull_up(BUTTON_B_PIN);

}

void bitdoglab_display_setup(u8g2_t *u8g2) {
    // Inicialação a comunicação i2c
    i2c_init(SSD1306_I2C_INSTANCE, SSD1306_I2C_CLOCK * 1000);
    gpio_set_function(SSD1306_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(SSD1306_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(SSD1306_SDA_PIN);
    gpio_pull_up(SSD1306_SCL_PIN);
    // Inicialização da biblioteca
    u8g2_Setup_ssd1306_i2c_128x64_noname_f(u8g2, U8G2_R0, u8g2_byte_hw_i2c, u8g2_gpio_and_delay);  // Inicializa a struct do u8g2
}

uint8_t u8g2_gpio_and_delay(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
  static JOYSTICK_DIRECTION dir;
  if (msg == U8X8_MSG_GPIO_MENU_NEXT || msg == U8X8_MSG_GPIO_MENU_PREV || msg == U8X8_MSG_GPIO_MENU_UP || msg == U8X8_MSG_GPIO_MENU_DOWN)
  {
    dir = joystick_get_direction();
  }
  switch(msg)
  {
    case U8X8_MSG_GPIO_AND_DELAY_INIT:	// called once during init phase of u8g2/u8x8
      break;							// can be used to setup pins
    case U8X8_MSG_DELAY_NANO:			// delay arg_int * 1 nano second
      sleep_us(1);
      break;    
    case U8X8_MSG_DELAY_100NANO:		// delay arg_int * 100 nano seconds
      sleep_us(1);
      break;
    case U8X8_MSG_DELAY_10MICRO:		// delay arg_int * 10 micro seconds
      sleep_us(arg_int*10);
      break;
    case U8X8_MSG_DELAY_MILLI:			// delay arg_int * 1 milli second
      sleep_ms(arg_int);
      break;
    case U8X8_MSG_DELAY_I2C:				// arg_int is the I2C speed in 100KHz, e.g. 4 = 400 KHz
      sleep_us(5 / arg_int);
      break;							// arg_int=1: delay by 5us, arg_int = 4: delay by 1.25us
    case U8X8_MSG_GPIO_MENU_SELECT:
      u8x8_SetGPIOResult(u8x8, gpio_get(BUTTON_A_PIN));
      break;
    case U8X8_MSG_GPIO_MENU_HOME:
      u8x8_SetGPIOResult(u8x8, gpio_get(BUTTON_B_PIN));
      break;
    case U8X8_MSG_GPIO_MENU_NEXT:
      u8x8_SetGPIOResult(u8x8, !(dir == RIGHT));
      break;
    case U8X8_MSG_GPIO_MENU_PREV:
      u8x8_SetGPIOResult(u8x8, !(dir == LEFT));
      break;
    case U8X8_MSG_GPIO_MENU_UP:
      u8x8_SetGPIOResult(u8x8, !(dir == UP));
      break;
    case U8X8_MSG_GPIO_MENU_DOWN:
      u8x8_SetGPIOResult(u8x8, !(dir == DOWN));
      break;
    default:
      u8x8_SetGPIOResult(u8x8, 1);			// default return value
      break;
  }
  return 1;
}

uint8_t u8g2_byte_hw_i2c(u8x8_t *u8x8, uint8_t msg, uint8_t arg_int, void *arg_ptr)
{
  static uint8_t buffer[32];		/* u8g2/u8x8 will never send more than 32 bytes between START_TRANSFER and END_TRANSFER */
  static uint8_t buf_idx;
  uint8_t *data;
 
  switch(msg)
  {
    case U8X8_MSG_BYTE_SEND:
      data = (uint8_t *)arg_ptr;      
      while( arg_int > 0 )
      {
        buffer[buf_idx++] = *data;
        data++;
        arg_int--;
      }      
      break;
    case U8X8_MSG_BYTE_INIT:
      input_init();
      break;
    case U8X8_MSG_BYTE_SET_DC:
      /* ignored for i2c */
      break;
    case U8X8_MSG_BYTE_START_TRANSFER:
      buf_idx = 0;
      break;
    case U8X8_MSG_BYTE_END_TRANSFER:
      i2c_write_blocking(SSD1306_I2C_INSTANCE, SSD1306_I2C_ADDRESS, (uint8_t*) buffer, buf_idx, false);
      break;
    default:
      return 0;
  }
  return 1;
}