/**
  ******************************************************************************
  * @file    adc1283.c
  * @brief   ADC1283 12-bit 8-channel ADC driver implementation
  * @author
  * @date    2026
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "adc1283.h"

/* Private function prototypes -----------------------------------------------*/
static inline void ADC1283_CS_Low(ADC1283_Handle_t *hadc);
static inline void ADC1283_CS_High(ADC1283_Handle_t *hadc);
static ADC1283_Status_t ADC1283_ReadRaw(ADC1283_Handle_t *hadc,
                                        uint8_t control_byte,
                                        uint16_t *value);

/* Private functions ---------------------------------------------------------*/

/**
  * @brief  Set CS pin low
  * @param  hadc: Pointer to ADC1283 handle
  * @retval None
  */
static inline void ADC1283_CS_Low(ADC1283_Handle_t *hadc) {
    HAL_GPIO_WritePin(hadc->cs_port, hadc->cs_pin, GPIO_PIN_RESET);
}

/**
  * @brief  Set CS pin high
  * @param  hadc: Pointer to ADC1283 handle
  * @retval None
  */
static inline void ADC1283_CS_High(ADC1283_Handle_t *hadc) {
    HAL_GPIO_WritePin(hadc->cs_port, hadc->cs_pin, GPIO_PIN_SET);
}

/**
  * @brief  Read raw ADC value with control byte
  * @param  hadc: Pointer to ADC1283 handle
  * @param  control_byte: Control byte to send
  * @param  value: Pointer to store raw value
  * @retval ADC1283_Status_t
  */
static ADC1283_Status_t ADC1283_ReadRaw(ADC1283_Handle_t *hadc,
                                        uint8_t control_byte,
                                        uint16_t *value) {
    HAL_StatusTypeDef status;
    uint8_t tx_data[2] = {control_byte, 0x00};
    uint8_t rx_data[2] = {0};

    // Pull CS low
    ADC1283_CS_Low(hadc);

    // Small delay for setup time
    for(volatile uint16_t i = 0; i < 10; i++);

    // Transmit control byte and receive data
    status = HAL_SPI_TransmitReceive(hadc->hspi, tx_data, rx_data, 2, hadc->timeout);

    // Pull CS high
    ADC1283_CS_High(hadc);

    if (status != HAL_OK) {
        if (status == HAL_TIMEOUT) {
            return ADC1283_TIMEOUT;
        }
        return ADC1283_ERROR;
    }

    // ADC1283 returns 12-bit data in 2 bytes:
    // First byte: upper 4 bits of data (MSB) + 4 don't care bits
    // Second byte: lower 8 bits of data (LSB)
    // Extract 12-bit value (MSB first format)
    *value = ((uint16_t)(rx_data[0] & 0x0F) << 8) | rx_data[1];

    return ADC1283_OK;
}

/* Exported functions --------------------------------------------------------*/

/**
  * @brief  Initialize ADC1283
  * @param  hadc: Pointer to ADC1283 handle
  * @param  hspi: Pointer to SPI handle
  * @param  cs_port: Chip Select GPIO port
  * @param  cs_pin: Chip Select GPIO pin
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_Init(ADC1283_Handle_t *hadc,
                              SPI_HandleTypeDef *hspi,
                              GPIO_TypeDef *cs_port,
                              uint16_t cs_pin) {
    // Validate parameters
    if (hadc == NULL || hspi == NULL || cs_port == NULL) {
        return ADC1283_INVALID_PARAM;
    }

    // Initialize handle
    hadc->hspi = hspi;
    hadc->cs_port = cs_port;
    hadc->cs_pin = cs_pin;
    hadc->timeout = ADC1283_DEFAULT_TIMEOUT;

    // Set CS pin high (idle state)
    ADC1283_CS_High(hadc);

    return ADC1283_OK;
}

/**
  * @brief  Read ADC value from specified channel
  * @param  hadc: Pointer to ADC1283 handle
  * @param  channel: Channel number (0-7)
  * @param  value: Pointer to store ADC value
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_ReadChannel(ADC1283_Handle_t *hadc,
                                     ADC1283_Channel_t channel,
                                     uint16_t *value) {
    // Validate parameters
    if (hadc == NULL || value == NULL) {
        return ADC1283_INVALID_PARAM;
    }

    if (channel > ADC1283_CH7) {
        return ADC1283_INVALID_PARAM;
    }

    // Build control byte for ADC1283
    // Format: X X ADD2 ADD1 ADD0 X X X (bits 5-3 are channel address)
    uint8_t control_byte = channel;

    // Read the ADC value
    return ADC1283_ReadRaw(hadc, control_byte, value);
}

/**
  * @brief  Read ADC voltage from specified channel
  * @param  hadc: Pointer to ADC1283 handle
  * @param  channel: Channel number (0-7)
  * @param  voltage: Pointer to store voltage value
  * @param  vref: Reference voltage (V)
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_ReadVoltage(ADC1283_Handle_t *hadc,
                                     ADC1283_Channel_t channel,
                                     float *voltage,
                                     float vref) {
    uint16_t raw_value;
    ADC1283_Status_t status;

    // Validate parameters
    if (voltage == NULL || vref <= 0.0f) {
        return ADC1283_INVALID_PARAM;
    }

    // Read raw ADC value
    status = ADC1283_ReadChannel(hadc, channel, &raw_value);

    if (status != ADC1283_OK) {
        return status;
    }

    // Convert to voltage
    *voltage = ((float)raw_value / (float)ADC1283_RESOLUTION) * vref;

    return ADC1283_OK;
}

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
                                               uint8_t count) {
    ADC1283_Status_t status;

    // Validate parameters
    if (hadc == NULL || channels == NULL || values == NULL || count == 0) {
        return ADC1283_INVALID_PARAM;
    }

    if (count > ADC1283_MAX_CHANNELS) {
        return ADC1283_INVALID_PARAM;
    }

    // Read each channel
    for (uint8_t i = 0; i < count; i++) {
        status = ADC1283_ReadChannel(hadc, channels[i], &values[i]);
        if (status != ADC1283_OK) {
            return status;
        }
    }

    return ADC1283_OK;
}

/**
  * @brief  Set SPI timeout value
  * @param  hadc: Pointer to ADC1283 handle
  * @param  timeout: Timeout value in milliseconds
  * @retval ADC1283_Status_t
  */
ADC1283_Status_t ADC1283_SetTimeout(ADC1283_Handle_t *hadc, uint32_t timeout) {
    // Validate parameters
    if (hadc == NULL || timeout == 0) {
        return ADC1283_INVALID_PARAM;
    }

    hadc->timeout = timeout;

    return ADC1283_OK;
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
