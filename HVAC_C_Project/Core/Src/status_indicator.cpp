/*
 * status_indicator.cpp
 * Controls power and position indication LEDs
 * C++17 class implementation
 * Trace: SWE-REQ-021, SWE-REQ-022, SWE-REQ-023, SWE-REQ-024, SWE-REQ-025,
 *        SWE-REQ-026, SWE-REQ-027, SWE-REQ-029, SWE-REQ-044
 */
#include "status_indicator.h"

/* Configures GPIO pins, power LED on, position LEDs off */
/* Equivalent of StatusIndicator_Init() */
void StatusIndicator::init()
{
    GPIO_InitTypeDef gpioInit = {};
    gpioInit.Pin   = kLedPowerPin | GPIO_PIN_1 | GPIO_PIN_2 |
                     GPIO_PIN_3  | GPIO_PIN_4 | GPIO_PIN_5;
    gpioInit.Mode  = GPIO_MODE_OUTPUT_PP;
    gpioInit.Pull  = GPIO_NOPULL;
    gpioInit.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &gpioInit);

    /* Turn power LED ON, all position LEDs off */
    HAL_GPIO_WritePin(kLedPowerPort, kLedPowerPin, GPIO_PIN_SET);
    for (uint8_t i = 0U; i < kPositionLedCount; ++i)
    {
        HAL_GPIO_WritePin(kLedPosPort, kLedPosPins[i], GPIO_PIN_RESET);
    }
}

/* Updates position LEDs — equivalent of StatusIndicator_Update() */
void StatusIndicator::update(bool positionValid, uint8_t logicalPosition)
{
    /* Turn OFF all position LEDs */
    for (uint8_t i = 0U; i < kPositionLedCount; ++i)
    {
        HAL_GPIO_WritePin(kLedPosPort, kLedPosPins[i], GPIO_PIN_RESET);
    }

    /* Position 0 -> no green LED */
    if (positionValid && (logicalPosition > 0U) &&
        (logicalPosition <= kPositionLedCount))
    {
        /* position 1 -> LED 0, position 2 -> LED 1, ... position 5 -> LED 4 */
        HAL_GPIO_WritePin(kLedPosPort,
                          kLedPosPins[logicalPosition - 1U],
                          GPIO_PIN_SET);
    }
}

/* Sets power LED — equivalent of StatusIndicator_SetPowerLED() */
void StatusIndicator::setPowerLED(bool on)
{
    HAL_GPIO_WritePin(kLedPowerPort, kLedPowerPin,
                      on ? GPIO_PIN_SET : GPIO_PIN_RESET);
}
