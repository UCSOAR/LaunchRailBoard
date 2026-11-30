/**
 ******************************************************************************
 * File Name          : DebugTask.hpp
 * Description        :
 ******************************************************************************
 */
#ifndef CUBE_SYSTEM_DEBUG_TASK_HPP_
#define CUBE_SYSTEM_DEBUG_TASK_HPP_
/* Includes ------------------------------------------------------------------*/
#include "Task.hpp"
#include "SystemDefines.hpp"
#include "UARTDriver.hpp"

/* Enums ------------------------------------------------------------------*/
enum DEBUG_TASK_COMMANDS {
  DEBUG_TASK_COMMAND_NONE = 0,
  EVENT_DEBUG_RX_COMPLETE
};

/* Macros ------------------------------------------------------------------*/
constexpr uint16_t DEBUG_RX_BUFFER_SZ_BYTES = 32;

/* Class ------------------------------------------------------------------*/
/**
 * @brief Receives and dispatches text commands from the debug UART.
 *
 * USART2 input is collected by interrupt and processed by the task after a
 * carriage-return terminator. Sensor and communications commands are forwarded
 * to their owning tasks.
 */
class DebugTask : public Task, public UARTReceiverBase {
 public:
  static DebugTask& Inst() {
    static DebugTask inst;
    return inst;
  }

  /** @brief Creates and starts the debug-console task. */
  void InitTask();

  // Interrupt receive callback
  /**
   * @brief Appends a received UART byte and notifies the task on message end.
   * @param errors UART error flags supplied by the receiver driver.
   */
  void InterruptRxData(uint8_t errors);

 protected:
  /** @brief Static FreeRTOS entry point forwarding to the singleton instance. */
  static void RunTask(void* pvParams) {
    DebugTask::Inst().Run(pvParams);
  }  // Static Task Interface, passes control to the instance Run();

  /** @brief Waits for completed console input and dispatches each command. */
  void Run(void* pvParams);  // Main run code

  void ConfigureUART();

  /**
   * @brief Parses a console command and sends the corresponding task command.
   * @param msg Null-terminated command string.
   */
  void HandleDebugMessage(const char* msg);
  // void HandleCommand(Command& cm);

  /** @brief Arms interrupt-driven reception for the next UART character. */
  bool ReceiveData();

  // Helper functions
  /**
   * @brief Parses the integer suffix of a command string.
   * @param msg Null-terminated input string.
   * @param identifierLen Number of leading identifier characters to skip.
   * @return Parsed value, or ERRVAL when the suffix is missing or invalid.
   */
  static int32_t ExtractIntParameter(const char* msg, uint16_t identifierLen);

  // Member variables
  uint8_t debugBuffer[DEBUG_RX_BUFFER_SZ_BYTES + 1];
  uint8_t debugMsgIdx;
  bool isDebugMsgReady;

  uint8_t debugRxChar;  // Character received from UART Interrupt

  UARTDriver* const kUart_;  // UART Driver

 private:
  DebugTask();                             // Private constructor
  DebugTask(const DebugTask&);             // Prevent copy-construction
  DebugTask& operator=(const DebugTask&);  // Prevent assignment
};

#endif  // CUBE_SYSTEM_DEBUG_TASK_HPP_
