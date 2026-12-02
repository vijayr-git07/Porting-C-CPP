/*
 * status_indicator.h
 * Software Unit: Status Indicator
 * Responsibility: Manages power and position status LEDs
 * Trace: SWE-REQ-021, SWE-REQ-022, SWE-REQ-023, SWE-REQ-024, SWE-REQ-025,
 *        SWE-REQ-026, SWE-REQ-027, SWE-REQ-029, SWE-REQ-044
 *
 * C++17 Conversion: Encapsulated into StatusIndicator class.
 */
#ifndef STATUS_INDICATOR_H
#define STATUS_INDICATOR_H

#include <cstdint>
#include <array>
#include "stm32f4xx_hal.h"

/* Corrected from 6 to 5 to match actual position LED count (PC1-PC5) */
static constexpr uint8_t kIndicatorNum = 5U;

class StatusIndicator
{
public:
    /** @brief Default constructor. No mutable instance state. */
    StatusIndicator() = default;

    /**
     * @brief Configures PC0-PC5 as GPIO outputs. Power LED on, position LEDs off.
     *        Must be called after MX_GPIO_Init().
     */
    void init();

    /**
     * @brief Updates position LEDs based on current valid position.
     * @param position_valid 1 if position is valid, 0 otherwise.
     * @param logical_position Current logical flap position (1-5 for LEDs).
     */
    void update(uint8_t position_valid, uint8_t logical_position);

    /**
     * @brief Explicitly controls power LED (PC0) on or off.
     * @param onoff 1 = ON, 0 = OFF.
     */
    void setPowerLED(uint8_t onoff);

private:
    static constexpr std::array<uint16_t, 5> kLedPosPins = {{
        GPIO_PIN_1, GPIO_PIN_2, GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5
    }};
};

#endif /* STATUS_INDICATOR_H */
