/*
 * position_sensing.cpp
 * Implements ADC reading, maps to logical flap position indices
 * C++17 class implementation
 * Trace: SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-016, SWE-REQ-017,
 *        SWE-REQ-018, SWE-REQ-019, SWE-REQ-020, SWE-REQ-040, SWE-REQ-041
 */
#include "position_sensing.h"

/* Constructor — equivalent of PositionSensing_Init() */
PositionSensing::PositionSensing(ADC_HandleTypeDef& adc)
    : m_adc{adc}
    , m_adcValue{0U}
    , m_logicalPosition{kFlapPositionInvalid}
    , m_positionValid{false}
{
}

/* Private: maps raw ADC value to coarse logical position */
uint8_t PositionSensing::getFromADC(uint16_t adc) const
{
    if (adc > 4000U) { return 0U; }
    if (adc > 3750U) { return 1U; }
    if (adc > 3480U) { return 2U; }
    if (adc > 2500U) { return 3U; }
    if (adc > 1000U) { return 4U; }
    return 5U;
}

/* Reads ADC, maps to logical position — equivalent of PositionSensing_Update() */
void PositionSensing::update()
{
    HAL_ADC_Start(&m_adc);
    if (HAL_ADC_PollForConversion(&m_adc, 2U) == HAL_OK)
    {
        m_adcValue = static_cast<uint16_t>(HAL_ADC_GetValue(&m_adc));
        m_logicalPosition = getFromADC(m_adcValue);
        m_positionValid = true;
    }
    else
    {
        m_logicalPosition = kFlapPositionInvalid;
        m_positionValid = false;
    }
}

/* Returns current logical position — equivalent of PositionSensing_GetPosition() */
bool PositionSensing::getPosition(uint8_t& pos_out) const
{
    if (m_positionValid)
    {
        pos_out = m_logicalPosition;
        return true;
    }
    return false;
}

/* Returns position validity — equivalent of PositionSensing_IsValid() */
bool PositionSensing::isValid() const
{
    return m_positionValid;
}

/* Precise stop detection — equivalent of PositionSensing_IsAtTarget() */
bool PositionSensing::isAtTarget(uint8_t target) const
{
    if (target >= kFlapPositionNum)
    {
        return false;
    }

    return (m_adcValue >= kStopRanges[target].min) &&
           (m_adcValue <= kStopRanges[target].max);
}
