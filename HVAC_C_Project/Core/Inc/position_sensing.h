/*
 * position_sensing.h
 * Software Unit: Position Sensing
 * Responsibility: Acquires ADC reading from potentiometer, maps to logical position (0-5)
 * C++17 class-based architecture with constructor-injected HAL handle
 * Trace: SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-016, SWE-REQ-017,
 *        SWE-REQ-018, SWE-REQ-019, SWE-REQ-020, SWE-REQ-040, SWE-REQ-041
 */
#ifndef POSITION_SENSING_H
#define POSITION_SENSING_H

#include "main.h"
#include <cstdint>

class PositionSensing
{
public:
    static constexpr uint8_t kFlapPositionNum     = 6U;
    static constexpr uint8_t kFlapPositionInvalid  = 0xFFU;

    explicit PositionSensing(ADC_HandleTypeDef& adc);

    PositionSensing(const PositionSensing&) = delete;
    PositionSensing& operator=(const PositionSensing&) = delete;
    PositionSensing(PositionSensing&&) = delete;
    PositionSensing& operator=(PositionSensing&&) = delete;

    void    update();
    bool    getPosition(uint8_t& pos_out) const;
    bool    isValid() const;
    bool    isAtTarget(uint8_t target) const;

private:
    struct StopRange
    {
        uint16_t min;
        uint16_t max;
    };

    static constexpr StopRange kStopRanges[kFlapPositionNum] =
    {
        {4055, 4065},
        {3837, 3857},
        {3563, 3593},
        {3309, 3329},
        {2022, 2042},
        { 315,  335}
    };

    uint8_t getFromADC(uint16_t adc) const;

    ADC_HandleTypeDef& m_adc;
    uint16_t           m_adcValue;
    uint8_t            m_logicalPosition;
    bool               m_positionValid;
};

#endif /* POSITION_SENSING_H */
