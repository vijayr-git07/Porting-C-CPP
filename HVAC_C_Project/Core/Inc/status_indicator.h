/*
 * status_indicator.h
 * Software Unit: Status Indicator
 * Responsibility: Manages power and position status LEDs
 * C++17 class-based architecture
 * Trace: SWE-REQ-021, SWE-REQ-022, SWE-REQ-023, SWE-REQ-024, SWE-REQ-025,
 *        SWE-REQ-026, SWE-REQ-027, SWE-REQ-029, SWE-REQ-044
 */
#ifndef STATUS_INDICATOR_H
#define STATUS_INDICATOR_H

#include "main.h"
#include <cstdint>

class StatusIndicator
{
public:
    StatusIndicator() = default;

    StatusIndicator(const StatusIndicator&) = delete;
    StatusIndicator& operator=(const StatusIndicator&) = delete;
    StatusIndicator(StatusIndicator&&) = delete;
    StatusIndicator& operator=(StatusIndicator&&) = delete;

    void init();
    void update(bool positionValid, uint8_t logicalPosition);
    void setPowerLED(bool on);

private:
    static constexpr uint8_t  kPositionLedCount = 5U;

    static constexpr GPIO_TypeDef* kLedPowerPort = GPIOC;
    static constexpr uint16_t     kLedPowerPin  = GPIO_PIN_0;
    static constexpr GPIO_TypeDef* kLedPosPort   = GPIOC;

    static constexpr uint16_t kLedPosPins[kPositionLedCount] =
    {
        GPIO_PIN_1, GPIO_PIN_2, GPIO_PIN_3, GPIO_PIN_4, GPIO_PIN_5
    };
};

#endif /* STATUS_INDICATOR_H */
