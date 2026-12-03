/*
 * motor_controller.cpp
 * Implements DC motor drive logic for HVAC flap positioning
 * C++17 class implementation
 * Trace: SWE-REQ-003, SWE-REQ-004, SWE-REQ-008, SWE-REQ-009, SWE-REQ-010,
 *        SWE-REQ-013, SWE-REQ-014, SWE-REQ-015, SWE-REQ-035, SWE-REQ-047, SWE-REQ-054
 */
#include "motor_controller.h"

/* Constructor — stores references, initialises state to safe defaults */
MotorController::MotorController(TIM_HandleTypeDef& tim, PositionSensing& posSensing)
    : m_tim{tim}
    , m_positionSensing{posSensing}
    , m_motorState{MotorState::Stopped}
    , m_targetPosition{0U}
    , m_movementActive{false}
{
}

/* GPIO + PWM hardware init — equivalent of MotorController_Init() */
void MotorController::init()
{
    /* Configure IN1 and IN2 as normal output */
    GPIO_InitTypeDef gpioInit = {};
    gpioInit.Pin   = kPinDirFwd | kPinDirRev;
    gpioInit.Mode  = GPIO_MODE_OUTPUT_PP;
    gpioInit.Pull  = GPIO_NOPULL;
    gpioInit.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(kGpioPortDir, &gpioInit);

    /* SWE-REQ-009: Set outputs safe */
    m_motorState     = MotorState::Stopped;
    m_targetPosition = 0U;
    m_movementActive = false;

    /* Ensure PWM/GPIOs are safe */
    HAL_GPIO_WritePin(kGpioPortDir, kPinDirFwd, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(kGpioPortDir, kPinDirRev, GPIO_PIN_RESET);

    /* Start PWM channel for motor */
    HAL_TIM_PWM_Start(&m_tim, kPwmChannel);
}

/* Initiates movement — equivalent of MotorController_MoveTo() */
void MotorController::moveTo(uint8_t targetPosition)
{
    /* SWE-REQ-009: Initiate movement to target position */
    m_targetPosition = targetPosition;
    uint8_t currentPosition = 0U;

    if (m_positionSensing.getPosition(currentPosition))
    {
        if (currentPosition == m_targetPosition)
        {
            /* At target already, no move */
            abort();
            return;
        }
        /* Decide direction */
        if (currentPosition < m_targetPosition)
        {
            HAL_GPIO_WritePin(kGpioPortDir, kPinDirFwd, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(kGpioPortDir, kPinDirRev, GPIO_PIN_SET);
            m_motorState = MotorState::MovingFwd;
        }
        else
        {
            HAL_GPIO_WritePin(kGpioPortDir, kPinDirFwd, GPIO_PIN_SET);
            HAL_GPIO_WritePin(kGpioPortDir, kPinDirRev, GPIO_PIN_RESET);
            m_motorState = MotorState::MovingRev;
        }
        m_movementActive = true;
        HAL_TIM_PWM_Start(&m_tim, kPwmChannel);
    }
    else
    {
        /* Invalid position, abort */
        abort();
    }
}

/* Checks position feedback during movement — equivalent of MotorController_Update() */
void MotorController::update()
{
    /* SWE-REQ-010: Stop at target or if invalid */
    if (m_movementActive)
    {
        m_positionSensing.update();
        uint8_t currentPosition = 0U;

        if (m_positionSensing.getPosition(currentPosition))
        {
            if (m_positionSensing.isAtTarget(m_targetPosition))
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

/* Immediately stops motor — equivalent of MotorController_Abort() */
void MotorController::abort()
{
    m_motorState     = MotorState::Stopped;
    m_movementActive = false;

    HAL_GPIO_WritePin(kGpioPortDir, kPinDirFwd, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(kGpioPortDir, kPinDirRev, GPIO_PIN_RESET);
    HAL_TIM_PWM_Stop(&m_tim, kPwmChannel);
}

/* Returns current motor state — equivalent of MotorController_GetState() */
MotorState MotorController::getState() const
{
    return m_motorState;
}

/* Returns movement status — equivalent of MotorController_IsMoving() */
bool MotorController::isMoving() const
{
    return m_movementActive;
}

/* Returns target position — equivalent of MotorController_GetTarget() */
bool MotorController::getTarget(uint8_t& target) const
{
    if (!m_movementActive &&
        (m_targetPosition < 6U))
    {
        target = m_targetPosition;
        return true;
    }
    return false;
}
