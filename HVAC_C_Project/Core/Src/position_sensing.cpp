/*
 * position_sensing.cpp
 * Implements ADC reading, maps to logical flap position indices
 * Trace: SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-016, SWE-REQ-017,
 *        SWE-REQ-018, SWE-REQ-019, SWE-REQ-020, SWE-REQ-040, SWE-REQ-041
 *
 * C++17 Conversion: PositionSensing class implementation.
 * - Removed extern ADC handle; uses constructor-injected reference.
 * - Converted static state to private members.
 * - Converted Position_GetFromADC to private method getFromADC.
 * - Converted s_stop_ranges to static constexpr std::array.
 */
#include "position_sensing.h"

/* ---------- Constructor (replaces PositionSensing_Init) ---------- */
PositionSensing::PositionSensing(ADC_HandleTypeDef& adc)
    : m_adc_handle(adc)
    , m_adc_value(0U)
    , m_logical_position(kPositionInvalid)
    , m_position_valid(0U)
{
}

/* ---------- Private: coarse ADC-to-position mapping ---------- */
uint8_t PositionSensing::getFromADC(uint16_t adc)
{
    if (adc > 4000U) return 0U;
    if (adc > 3750U) return 1U;
    if (adc > 3480U) return 2U;
    if (adc > 2500U) return 3U;
    if (adc > 1000U) return 4U;
    return 5U;
}

/* ---------- Public: precise stop-window check ---------- */
uint8_t PositionSensing::isAtTarget(uint8_t target)
{
    if (target >= 6U)
    {
        return 0U;
    }

    if ((m_adc_value >= kStopRanges[target].min) &&
        (m_adc_value <= kStopRanges[target].max))
    {
        return 1U;
    }

    return 0U;
}

/* ---------- Public: perform ADC conversion and update state ---------- */
void PositionSensing::update()
{
    HAL_ADC_Start(&m_adc_handle);
    if (HAL_ADC_PollForConversion(&m_adc_handle, 2) == HAL_OK)
    {
        m_adc_value = static_cast<uint16_t>(HAL_ADC_GetValue(&m_adc_handle));

        m_logical_position = getFromADC(m_adc_value);
        m_position_valid = 1U;
    }
    else
    {
        m_logical_position = kPositionInvalid;
        m_position_valid = 0U;
    }
}

/* ---------- Public: get current logical position ---------- */
uint8_t PositionSensing::getPosition(uint8_t& pos_out)
{
    if (m_position_valid != 0U)
    {
        pos_out = m_logical_position;
        return 1U;
    }
    return 0U;
}

/* ---------- Public: position validity flag ---------- */
uint8_t PositionSensing::isValid()
{
    return m_position_valid;
}
