
/**
 * @file    max7219.h
 * @brief   MAX7219 7-segment display driver header
 * @author  Ted Wang
 * @date    2025-09-10
 *
 * @details
 * Provides API and register/mapping definitions for MAX7219 8-digit 7-segment display control.
 * All functions and enums are documented for professional embedded development.
 */


#ifndef MAX7219_H_
#define MAX7219_H_


#include "main.h"
#include <stdbool.h>


/** Number of digits supported by MAX7219 (fixed to 8) */
#define NUMBER_OF_DIGITS   8
/** SPI port used for communication (default: hspi1) */
#define SPI_PORT           hspi1


/** SPI handle for MAX7219 communication */
extern SPI_HandleTypeDef SPI_PORT;


/**
 * @enum MAX7219_REGISTERS
 * @brief Register addresses for MAX7219 control
 */
typedef enum {
	REG_NO_OP         = 0x00, /**< No operation */
	REG_DIGIT_0       = 0x01, /**< Digit 0 register */
	REG_DIGIT_1       = 0x02, /**< Digit 1 register */
	REG_DIGIT_2       = 0x03, /**< Digit 2 register */
	REG_DIGIT_3       = 0x04, /**< Digit 3 register */
	REG_DIGIT_4       = 0x05, /**< Digit 4 register */
	REG_DIGIT_5       = 0x06, /**< Digit 5 register */
	REG_DIGIT_6       = 0x07, /**< Digit 6 register */
	REG_DIGIT_7       = 0x08, /**< Digit 7 register */
	REG_DECODE_MODE   = 0x09, /**< Decode mode register */
	REG_INTENSITY     = 0x0A, /**< Intensity register */
	REG_SCAN_LIMIT    = 0x0B, /**< Scan limit register */
	REG_SHUTDOWN      = 0x0C, /**< Shutdown register */
	REG_DISPLAY_TEST  = 0x0F  /**< Display test register */
} MAX7219_REGISTERS;


/**
 * @enum MAX7219_Digits
 * @brief Logical digit positions for MAX7219 display
 */
typedef enum {
	DIGIT_1 = 1, DIGIT_2 = 2, DIGIT_3 = 3, DIGIT_4 = 4,
	DIGIT_5 = 5, DIGIT_6 = 6, DIGIT_7 = 7, DIGIT_8 = 8
} MAX7219_Digits;


/**
 * @enum MAX7219_Numeric
 * @brief Numeric and character encoding for MAX7219 display
 */
typedef enum {
	NUM_0      = 0x00, /**< Digit 0 */
	NUM_1      = 0x01, /**< Digit 1 */
	NUM_2      = 0x02, /**< Digit 2 */
	NUM_3      = 0x03, /**< Digit 3 */
	NUM_4      = 0x04, /**< Digit 4 */
	NUM_5      = 0x05, /**< Digit 5 */
	NUM_6      = 0x06, /**< Digit 6 */
	NUM_7      = 0x07, /**< Digit 7 */
	NUM_8      = 0x08, /**< Digit 8 */
	NUM_9      = 0x09, /**< Digit 9 */
	MINUS      = 0x0A, /**< Minus sign */
	LETTER_E   = 0x0B, /**< Letter E */
	LETTER_H   = 0x0C, /**< Letter H */
	LETTER_L   = 0x0D, /**< Letter L */
	LETTER_P   = 0x0E, /**< Letter P */
	BLANK      = 0x0F  /**< Blank (no segment) */
} MAX7219_Numeric;


/**
 * @brief Initialize MAX7219 display
 * @param intensivity Display brightness (0-15)
 */
void max7219_Init(uint8_t intensivity);

/**
 * @brief Set display brightness
 * @param intensivity Display brightness (0-15)
 */
void max7219_SetIntensivity(uint8_t intensivity);

/**
 * @brief Clear all digits on display
 */
void max7219_Clean(void);

/**
 * @brief Send raw data to MAX7219 register
 * @param addr Register address
 * @param data Data byte
 */
void max7219_SendData(uint8_t addr, uint8_t data);

/**
 * @brief Turn on display (exit shutdown mode)
 */
void max7219_Turn_On(void);

/**
 * @brief Turn off display (enter shutdown mode)
 */
void max7219_Turn_Off(void);

/**
 * @brief Enable BCD decode mode
 */
void max7219_Decode_On(void);

/**
 * @brief Disable BCD decode mode
 */
void max7219_Decode_Off(void);

/**
 * @brief Print a single digit with optional decimal point
 * @param position Digit position (1-8)
 * @param numeric Numeric/character value
 * @param point true to enable decimal point
 */
void max7219_PrintDigit(MAX7219_Digits position, MAX7219_Numeric numeric, bool point);

/**
 * @brief Print signed integer value starting at position
 * @param position Start digit position
 * @param value Integer value
 * @return Last digit position used
 */
MAX7219_Digits max7219_PrintItos(MAX7219_Digits position, int value);

/**
 * @brief Print unsigned integer value (n digits) starting at position
 * @param position Start digit position
 * @param value Unsigned integer value
 * @param n Number of digits
 * @return Last digit position used
 */
MAX7219_Digits max7219_PrintNtos(MAX7219_Digits position, uint32_t value, uint8_t n);

/**
 * @brief Print floating-point value (n digits) starting at position
 * @param position Start digit position
 * @param value Floating-point value
 * @param n Number of digits
 * @return Last digit position used
 */
MAX7219_Digits max7219_PrintFtos(MAX7219_Digits position, float value, uint8_t n);


#endif /* MAX7219_H_ */
