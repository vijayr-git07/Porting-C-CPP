/*
 * command_handler.cpp
 * Implements the Command Handler for UART command parsing/validation
 * Trace: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003, SWE-REQ-004, SWE-REQ-005,
 *        SWE-REQ-021, SWE-REQ-046, SWE-REQ-053, SWE-REQ-058
 *
 * C++17 Conversion: CommandHandler class implementation.
 * - Removed extern UART handle; uses constructor-injected reference.
 * - Converted CommandHandler_PollCommand to pollCommand member function.
 * - Output parameter changed from pointer to reference.
 */
#include "command_handler.h"

/* ---------- Constructor ---------- */
CommandHandler::CommandHandler(UART_HandleTypeDef& uart)
    : m_uart_handle(uart)
{
}

/* ---------- Public: poll UART for command ---------- */
uint8_t CommandHandler::pollCommand(uint8_t& cmd_out)
{
    uint8_t rx;
    if (HAL_UART_Receive(&m_uart_handle, &rx, 1, 10) == HAL_OK)
    {
        if ((rx >= '0') && (rx <= '5'))
        {
            cmd_out = static_cast<uint8_t>(rx - '0');
            return 1U;
        }
    }
    return 0U;
}
