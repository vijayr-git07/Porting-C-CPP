/*
 * motor_controller.h
 * Software Unit: Motor Controller
 * Responsibility: Motor enable/disable, direction control, move to logical position
 * Trace: SWE-REQ-003, SWE-REQ-004, SWE-REQ-008, SWE-REQ-009, SWE-REQ-010,
 *        SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-035, SWE-REQ-047, SWE-REQ-054
 *
 * C++17 Conversion: Encapsulated into MotorController class.
 */
#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <cstdint>
#include "stm32f4xx_hal.h"

/* Forward declaration to avoid circular include */
class PositionSensing;

/* Motor movement states (enum class replaces typedef enum) */
enum class MotorState : uint8_t
{
    Stopped       = 0,
    MovingForward = 1,
    MovingReverse = 2
};

class MotorController
{
public:
    /**
     * @brief Constructor. Stores TIM handle and PositionSensing references.
     *        Initializes state to stopped. No hardware operations.
     * @param tim Reference to TIM3 HAL handle.
     * @param pos_sensor Reference to PositionSensing object.
     */
    MotorController(TIM_HandleTypeDef& tim, PositionSensing& pos_sensor);

    /**
     * @brief Hardware initialization: configures motor GPIOs, sets safe state,
     *        starts PWM. Must be called after HAL peripheral init.
     */
    void init();

    /**
     * @brief Initiates motor movement toward specified target position.
     * @param target_position Target flap position (0-5).
     */
    void moveTo(uint8_t target_position);

    /**
     * @brief Called each superloop iteration. Checks position feedback
     *        and stops motor at target or on invalid feedback.
     */
    void update();

    /** @brief Immediately stops motor and sets safe state. */
    void abort();

    /** @brief Returns movement active flag (1=moving, 0=stopped). */
    uint8_t isMoving();

    /**
     * @brief Returns target position when motor is stopped.
     * @param target Output reference for target position.
     * @return 1 if valid target available, 0 otherwise.
     */
    uint8_t getTarget(uint8_t& target);

    /** @brief Returns current motor state enum. */
    MotorState getState();

private:
    TIM_HandleTypeDef& m_tim_handle;
    PositionSensing&   m_position_sensor;
    MotorState         m_motor_state;
    uint8_t            m_target_position;
    uint8_t            m_movement_active;
};

#endif /* MOTOR_CONTROLLER_H */
