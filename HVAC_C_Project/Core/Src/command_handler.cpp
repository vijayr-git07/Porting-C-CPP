/*
 * command_handler.cpp
 * Implements the Command Handler for UART command parsing/validation
 * C++17 class implementation
 * Trace: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003, SWE-REQ-004, SWE-REQ-005,
 *        SWE-REQ-021, SWE-REQ-046, SWE-REQ-053, SWE-REQ-058
 */
#include "command_handler.h"

/* Constructor — stores UART handle reference */
CommandHandler::CommandHandler(UART_HandleTypeDef& uart)
    : m_uart{uart}
{
}

/* Polls UART for command — equivalent of CommandHandler_PollCommand() */
bool CommandHandler::pollCommand(uint8_t& cmd_out)
{
    uint8_t rx = 0U;
    if (HAL_UART_Receive(&m_uart, &rx, 1U, 10U) == HAL_OK)
    {
        if ((rx >= '0') && (rx <= '5'))
        {
            cmd_out = static_cast<uint8_t>(rx - '0');
            return true;
        }
    }
    return false;
}
