/**
  ******************************************************************************
  * @file    adc1283.h
  * @brief   ADC1283 12-bit 8-channel ADC driver header file
  * @author
  * @date    2026
  ******************************************************************************
  * @attention
  *
  * ADC1283 is a 12-bit, 8-channel single-ended ADC with SPI interface
  * - Resolution: 12-bit
  * - Channels: 8 single-ended channels
  * - Interface: SPI (Mode 0,0 or 1,1)
  * - Max SPI Clock: 2 MHz
  *
  ******************************************************************************
  */

#ifndef __ADC1283_H
#define __ADC1283_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"  // STM32 serinize göre değiştirin (stm32f1xx_hal.h, stm32f4xx_hal.h, vb.)
#include <stdint.h>
#include <stdbool.h>

/* Exported types ------------------------------------------------------------*/

/**
  * @brief  ADC1283 Channel Selection
  */
typedef enum {
    ADC1283_CH0 = 0x00,  // Channel 0
    ADC1283_CH1 = 0x08,  // Channel 1
    ADC1283_CH2 = 0x10,  // Channel 2
    ADC1283_CH3 = 0x18,  // Channel 3
    ADC1283_CH4 = 0x20,  // Channel 4
    ADC1283_CH5 = 0x28,  // Channel 5
    ADC1283_CH6 = 0x30,  // Channel 6
    ADC1283_CH7 = 0x38   // Channel 7
} ADC1283_Channel_t;

/**
  * @brief  ADC1283 Handle Structure
  */
typedef struct {
    SPI_HandleTypeDef *hspi;           // SPI handle
    GPIO_TypeDef *cs_port;             // Chip Select GPIO port
    uint16_t cs_pin;                   // Chip Select GPIO pin
    uint32_t timeout;                  // SPI timeout value (ms)
} ADC1283_Handle_t;

/**
  * @brief  ADC1283 Status
  */
typedef enum {
    ADC1283_OK = 0,
    ADC1283_ERROR = 1,
    ADC1283_TIMEOUT = 2,
    ADC1283_INVALID_PARAM = 3
} ADC1283_Status_t;

/* Exported constants --------------------------------------------------------*/
#define ADC1283_RESOLUTION          4096    // 12-bit resolution (2^12)
#define ADC1283_MAX_CHANNELS        8       // Maximum number of channels
#define ADC1283_DEFAULT_TIMEOUT     100     // Default timeout (ms)


/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize ADC1283
  * @param  hadc: Pointer to ADC1283 handle
  * @param  hspi: Pointer to SPI handle
  * @param  cs_port: Chip Select GPIO port
  * @param  cs_pin: Chip Select GPIO pin
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_Init(ADC1283_Handle_t *hadc, SPI_HandleTypeDef *hspi,
                              GPIO_TypeDef *cs_port, uint16_t cs_pin);

/**
  * @brief  Read ADC value from specified channel
  * @param  hadc: Pointer to ADC1283 handle
  * @param  channel: Channel number (0-7)
  * @param  value: Pointer to store the ADC value (0-4095)
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_ReadChannel(ADC1283_Handle_t *hadc,
                                     ADC1283_Channel_t channel,
                                     uint16_t *value);

/**
  * @brief  Read ADC voltage from specified channel
  * @param  hadc: Pointer to ADC1283 handle
  * @param  channel: Channel number (0-7)
  * @param  voltage: Pointer to store voltage value (V)
  * @param  vref: Reference voltage (V)
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_ReadVoltage(ADC1283_Handle_t *hadc,
                                     ADC1283_Channel_t channel,
                                     float *voltage,
                                     float vref);

/**
  * @brief  Read multiple channels sequentially
  * @param  hadc: Pointer to ADC1283 handle
  * @param  channels: Array of channel numbers
  * @param  values: Array to store ADC values
  * @param  count: Number of channels to read
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_ReadMultipleChannels(ADC1283_Handle_t *hadc,
                                               ADC1283_Channel_t *channels,
                                               uint16_t *values,
                                               uint8_t count);

/**
  * @brief  Set SPI timeout value
  * @param  hadc: Pointer to ADC1283 handle
  * @param  timeout: Timeout value in milliseconds
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_SetTimeout(ADC1283_Handle_t *hadc, uint32_t timeout);

#ifdef __cplusplus
}
#endif

#endif /* __ADC1283_H */
