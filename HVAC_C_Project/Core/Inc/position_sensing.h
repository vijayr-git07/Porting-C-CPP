/*
 * position_sensing.h
 * Software Unit: Position Sensing
 * Responsibility: Acquires ADC reading from potentiometer, maps to logical position (0-5)
 * Trace: SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-016, SWE-REQ-017,
 *        SWE-REQ-018, SWE-REQ-019, SWE-REQ-020, SWE-REQ-040, SWE-REQ-041
 *
 * C++17 Conversion: Encapsulated into PositionSensing class.
 */
#ifndef POSITION_SENSING_H
#define POSITION_SENSING_H

#include <cstdint>
#include <array>
#include "stm32f4xx_hal.h"

/* Position constants (constexpr replaces #define) */
static constexpr uint8_t kPositionNum     = 6U;  /* 0 to 5 */
static constexpr uint8_t kPositionInvalid = 0xFFU;

/* Retained for interface completeness (unused in source) */
struct PositionRange
{
    uint16_t adc_min;
    uint16_t adc_max;
};

/* Precise stop-window structure */
struct PositionStopRange
{
    uint16_t min;
    uint16_t max;
};

class PositionSensing
{
public:
    /**
     * @brief Constructor. Stores ADC handle reference and initializes state.
     * @param adc Reference to ADC1 HAL handle (must be initialized before use).
     */
    explicit PositionSensing(ADC_HandleTypeDef& adc);

    /** @brief Performs ADC conversion and updates cached position. */
    void update();

    /**
     * @brief Returns current logical position if valid.
     * @param pos_out Output reference for logical position.
     * @return 1 if valid, 0 otherwise.
     */
    uint8_t getPosition(uint8_t& pos_out);

    /** @brief Returns position validity flag. */
    uint8_t isValid();

    /**
     * @brief Checks raw ADC value against precise stop window for target.
     * @param target Target position (0-5).
     * @return 1 if at target, 0 otherwise.
     */
    uint8_t isAtTarget(uint8_t target);

private:
    /** @brief Maps raw ADC value to logical position using coarse thresholds. */
    uint8_t getFromADC(uint16_t adc);

    ADC_HandleTypeDef& m_adc_handle;
    uint16_t m_adc_value;
    uint8_t  m_logical_position;
    uint8_t  m_position_valid;

    static constexpr std::array<PositionStopRange, 6> kStopRanges = {{
        {4055, 4065},
        {3837, 3857},
        {3563, 3593},
        {3309, 3329},
        {2022, 2042},
        { 315,  335}
    }};
};

#endif /* POSITION_SENSING_H */
