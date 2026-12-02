/*
 * motor_controller.cpp
 * Implements DC motor drive logic for HVAC flap positioning
 * Trace: SWE-REQ-003, SWE-REQ-004, SWE-REQ-008, SWE-REQ-009, SWE-REQ-010,
 *        SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-035, SWE-REQ-047, SWE-REQ-054
 *
 * C++17 Conversion: MotorController class implementation.
 * - Removed extern TIM handle; uses constructor-injected reference.
 * - Removed #include "position_sensing.h" extern coupling; uses DI reference.
 * - Converted static state variables to private members.
 * - Separated init() from constructor for hardware safety.
 * - PositionSensing calls via m_position_sensor reference.
 */
#include "motor_controller.h"
#include "position_sensing.h"

/* Motor hardware defines — retain as #define (HAL pointer macros) */
#define MOTOR_PWM_CHANNEL     TIM_CHANNEL_1
#define MOTOR_GPIO_PORT_DIR   GPIOB
#define MOTOR_PIN_DIR_FWD     GPIO_PIN_0
#define MOTOR_PIN_DIR_REV     GPIO_PIN_1

/* ---------- Constructor ---------- */
MotorController::MotorController(TIM_HandleTypeDef& tim, PositionSensing& pos_sensor)
    : m_tim_handle(tim)
    , m_position_sensor(pos_sensor)
    , m_motor_state(MotorState::Stopped)
    , m_target_position(0U)
    , m_movement_active(0U)
{
}

/* ---------- Public: hardware initialization ---------- */
void MotorController::init()
{
    /* Configure IN1 and IN2 as normal output */
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin   = MOTOR_PIN_DIR_FWD | MOTOR_PIN_DIR_REV;
    GPIO_InitStruct.Mode  = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull  = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(MOTOR_GPIO_PORT_DIR, &GPIO_InitStruct);

    /* Set outputs safe */
    m_motor_state      = MotorState::Stopped;
    m_target_position  = 0U;
    m_movement_active  = 0U;

    HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_FWD, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_REV, GPIO_PIN_RESET);

    /* Start PWM channel for motor */
    HAL_TIM_PWM_Start(&m_tim_handle, MOTOR_PWM_CHANNEL);
}

/* ---------- Public: initiate movement to target ---------- */
void MotorController::moveTo(uint8_t target_position)
{
    m_target_position = target_position;
    uint8_t current_position = 0U;

    if (m_position_sensor.getPosition(current_position) != 0U)
    {
        if (current_position == m_target_position)
        {
            /* At target already, no move */
            abort();
            return;
        }
        /* Decide direction */
        if (current_position < m_target_position)
        {
            HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_FWD, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_REV, GPIO_PIN_SET);
            m_motor_state = MotorState::MovingForward;
        }
        else
        {
            HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_FWD, GPIO_PIN_SET);
            HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_REV, GPIO_PIN_RESET);
            m_motor_state = MotorState::MovingReverse;
        }
        m_movement_active = 1U;
        HAL_TIM_PWM_Start(&m_tim_handle, MOTOR_PWM_CHANNEL);
    }
    else
    {
        /* Invalid position, abort */
        abort();
    }
}

/* ---------- Public: periodic update (called each superloop) ---------- */
void MotorController::update()
{
    if (m_movement_active != 0U)
    {
        m_position_sensor.update();
        uint8_t current_position = 0U;

        if (m_position_sensor.getPosition(current_position) != 0U)
        {
            if (m_position_sensor.isAtTarget(m_target_position) != 0U)
            {
                abort();
            }
        }
        else
        {
            /* Out-of-range, stop motor */
            abort();
        }
    }
}

/* ---------- Public: immediate stop ---------- */
void MotorController::abort()
{
    m_motor_state     = MotorState::Stopped;
    m_movement_active = 0U;

    HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_FWD, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_GPIO_PORT_DIR, MOTOR_PIN_DIR_REV, GPIO_PIN_RESET);
    HAL_TIM_PWM_Stop(&m_tim_handle, MOTOR_PWM_CHANNEL);
}

/* ---------- Public: get current motor state ---------- */
MotorState MotorController::getState()
{
    return m_motor_state;
}

/* ---------- Public: movement active flag ---------- */
uint8_t MotorController::isMoving()
{
    return m_movement_active;
}

/* ---------- Public: get target position ---------- */
uint8_t MotorController::getTarget(uint8_t& target)
{
    if ((m_movement_active == 0U) &&
        (m_target_position < 6U))
    {
        target = m_target_position;
        return 1U;
    }
    return 0U;
}
