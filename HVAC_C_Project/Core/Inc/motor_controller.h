/*
 * motor_controller.h
 * Software Unit: Motor Controller
 * Responsibility: Motor enable/disable, direction control, move to logical position
 * C++17 class-based architecture with constructor-injected HAL handle and PositionSensing reference
 * Trace: SWE-REQ-003, SWE-REQ-004, SWE-REQ-008, SWE-REQ-009, SWE-REQ-010,
 *        SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-035, SWE-REQ-047, SWE-REQ-054
 */
#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include "main.h"
#include "position_sensing.h"
#include <cstdint>

/* Motor movement states — converted from typedef enum to enum class */
enum class MotorState : uint8_t
{
    Stopped   = 0,
    MovingFwd = 1,
    MovingRev = 2
};

class MotorController
{
public:
    MotorController(TIM_HandleTypeDef& tim, PositionSensing& posSensing);

    MotorController(const MotorController&) = delete;
    MotorController& operator=(const MotorController&) = delete;
    MotorController(MotorController&&) = delete;
    MotorController& operator=(MotorController&&) = delete;

    void       init();
    void       moveTo(uint8_t targetPosition);
    void       update();
    void       abort();
    bool       isMoving() const;
    bool       getTarget(uint8_t& target) const;
    MotorState getState() const;

private:
    static constexpr uint32_t  kPwmChannel    = TIM_CHANNEL_1;
    static constexpr GPIO_TypeDef* kGpioPortDir = GPIOB;
    static constexpr uint16_t  kPinDirFwd     = GPIO_PIN_0;
    static constexpr uint16_t  kPinDirRev     = GPIO_PIN_1;

    TIM_HandleTypeDef& m_tim;
    PositionSensing&   m_positionSensing;
    MotorState         m_motorState;
    uint8_t            m_targetPosition;
    bool               m_movementActive;
};

#endif /* MOTOR_CONTROLLER_H */
