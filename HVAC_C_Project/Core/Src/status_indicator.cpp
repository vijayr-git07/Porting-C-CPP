/*
 * status_indicator.cpp
 * Controls power and position indication LEDs
 * Trace: SWE-REQ-021, SWE-REQ-022, SWE-REQ-023, SWE-REQ-024, SWE-REQ-025,
 *        SWE-REQ-026, SWE-REQ-027, SWE-REQ-029, SWE-REQ-044
 *
 * C++17 Conversion: StatusIndicator class implementation.
 * - Removed file-scoped static GPIO_InitStruct; now local in init().
 * - Converted s_led_pos_pins to static constexpr std::array kLedPosPins.
 * - Port/pin macros used directly (HAL pointer macros cannot be constexpr).
 */
#include "status_indicator.h"

/* GPIO port/pin defines — retain as #define (HAL pointer macros) */
#define LED_POWER_PORT  GPIOC
#define LED_POWER_PIN   GPIO_PIN_0
#define LED_POS_PORT    GPIOC

/* ---------- Public: GPIO initialization ---------- */
void StatusIndicator::init()
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = LED_POWER_PIN | GPIO_PIN_1 | GPIO_PIN_2 |
                          GPIO_PIN_3 | GPIO_PIN_4 | GPIO_PIN_5;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* Turn power LED ON, all position LEDs off */
    HAL_GPIO_WritePin(LED_POWER_PORT, LED_POWER_PIN, GPIO_PIN_SET);
    for (uint8_t i = 0U; i < kIndicatorNum; ++i)
    {
        HAL_GPIO_WritePin(LED_POS_PORT, kLedPosPins[i], GPIO_PIN_RESET);
    }
}

/* ---------- Public: update position LEDs ---------- */
void StatusIndicator::update(uint8_t position_valid, uint8_t logical_position)
{
    /* Turn OFF all position LEDs */
    for (uint8_t i = 0U; i < kIndicatorNum; ++i)
    {
        HAL_GPIO_WritePin(LED_POS_PORT, kLedPosPins[i], GPIO_PIN_RESET);
    }

    /* Position 0 → no green LED */
    if ((position_valid != 0U) && (logical_position > 0U) &&
        (logical_position <= kIndicatorNum))
    {
        HAL_GPIO_WritePin(LED_POS_PORT,
                          kLedPosPins[logical_position - 1U],
                          GPIO_PIN_SET);
    }
}

/* ---------- Public: power LED control ---------- */
void StatusIndicator::setPowerLED(uint8_t onoff)
{
    if (onoff != 0U)
    {
        HAL_GPIO_WritePin(LED_POWER_PORT, LED_POWER_PIN, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(LED_POWER_PORT, LED_POWER_PIN, GPIO_PIN_RESET);
    }
}
