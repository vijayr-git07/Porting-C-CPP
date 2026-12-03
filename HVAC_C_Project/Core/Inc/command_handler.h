/*
 * command_handler.h
 * Software Unit: Command Handler
 * Responsibility: Parses and validates user UART commands, manages target position requests
 * C++17 class-based architecture with constructor-injected UART handle
 * Trace: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003, SWE-REQ-004, SWE-REQ-005,
 *        SWE-REQ-021, SWE-REQ-046, SWE-REQ-053, SWE-REQ-058
 */
#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include "main.h"
#include <cstdint>

class CommandHandler
{
public:
    static constexpr uint8_t kCmdInvalid   = 0xFFU;
    static constexpr uint8_t kCmdMin       = 0U;
    static constexpr uint8_t kCmdMax       = 5U;
    static constexpr uint8_t kCmdUartBufLen = 8U;

    explicit CommandHandler(UART_HandleTypeDef& uart);

    CommandHandler(const CommandHandler&) = delete;
    CommandHandler& operator=(const CommandHandler&) = delete;
    CommandHandler(CommandHandler&&) = delete;
    CommandHandler& operator=(CommandHandler&&) = delete;

    bool pollCommand(uint8_t& cmd_out);

private:
    UART_HandleTypeDef& m_uart;
};

#endif /* COMMAND_HANDLER_H */
