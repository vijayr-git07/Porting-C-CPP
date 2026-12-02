/*
 * command_handler.h
 * Software Unit: Command Handler
 * Responsibility: Parses and validates user UART commands, manages target position requests
 * Trace: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003, SWE-REQ-004, SWE-REQ-005,
 *        SWE-REQ-021, SWE-REQ-046, SWE-REQ-053, SWE-REQ-058
 *
 * C++17 Conversion: Encapsulated into CommandHandler class.
 */
#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <cstdint>
#include "stm32f4xx_hal.h"

/* Command constants (constexpr replaces #define) */
static constexpr uint8_t kCmdInvalid    = 0xFFU;
static constexpr uint8_t kCmdMin        = 0U;
static constexpr uint8_t kCmdMax        = 5U;
static constexpr uint8_t kCmdUartBufLen = 8U;

/* Command state enum (retained for interface completeness, currently unused) */
enum class CmdState : uint8_t
{
    Idle             = 0,
    CommandReceived  = 1,
    Validated        = 2
};

class CommandHandler
{
public:
    /**
     * @brief Constructor. Stores UART handle reference.
     * @param uart Reference to USART2 HAL handle.
     */
    explicit CommandHandler(UART_HandleTypeDef& uart);

    /**
     * @brief Polls UART for a single-byte command with 10 ms timeout.
     *        Validates range '0'-'5' and writes logical position to output.
     * @param cmd_out Output reference for the received command (0-5).
     * @return 1 if valid command received, 0 otherwise.
     */
    uint8_t pollCommand(uint8_t& cmd_out);

private:
    UART_HandleTypeDef& m_uart_handle;
};

#endif /* COMMAND_HANDLER_H */
