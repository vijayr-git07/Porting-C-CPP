/*
 * command_handler.cpp
 * Implements the Command Handler for UART command parsing/validation
 * Trace: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003, SWE-REQ-004, SWE-REQ-005, SWE-REQ-021, SWE-REQ-046, SWE-REQ-053, SWE-REQ-058
 * Ported from C to C++ as per approved porting plan.
 */

extern "C" {
#include "command_handler.h"
#include "stm32f4xx_hal.h"
}

extern "C" {
    extern UART_HandleTypeDef huart2;
}

extern "C" uint8_t CommandHandler_PollCommand(uint8_t *cmd_out)
{
    uint8_t rx;
    if (HAL_UART_Receive(&huart2, &rx, 1, 10) == HAL_OK)
    {
        if ((rx >= '0') && (rx <= '5'))
        {
            *cmd_out = (uint8_t)(rx - '0');
            return 1U;
        }
    }
    return 0U;
}
