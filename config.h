#ifndef CONFIG_H
#define CONFIG_H

#include "driver/ledc.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MD_MAX72xx.h>

// PINS
#define BUZZER_PIN 17
#define BUTTON_1_PIN 16
#define BUTTON_2_PIN 5
#define MATRIX_DATA_PIN 23
#define MATRIX_CS_PIN 15
#define MATRIX_CLK_PIN 18
#define LCD_SDA_PIN 21
#define LCD_SCL_PIN 22
#define JOYSTICK_X_PIN 34
#define JOYSTICK_Y_PIN 35
#define JOYSTICK_SWITCH_PIN 19

// MATRIX
#define NUM_OF_MODULES 4
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define COLS COL_SIZE
#define ROWS ROW_SIZE * NUM_OF_MODULES

// LCD
#define LCD_ADDRESS 0x27

// JOYSTICK
#define JOYSTICK_LOWER_THRESHOLD 1000
#define JOYSTICK_UPPER_THRESHOLD 3000

// PROJECT INFO
#define PROJECT_NAME "Stack N Drop"

#endif
