/**
 * @file TelemetryTask.hpp
 * @author Shivam Desai
 * @date May 9, 2026
 * @brief Periodic telemetry scheduling task.
 */

#ifndef TELEMETRYTASK_HPP_
#define TELEMETRYTASK_HPP_

/************************************
 * INCLUDES
 ************************************/
#include "Task.hpp"
#include "SystemDefines.hpp"

/************************************
 * MACROS AND DEFINES
 ************************************/
constexpr uint16_t TELEMETRY_HEARTBEAT_TIMER_PERIOD_MS = 2000; // 2s between heartbeat telemetry
constexpr uint16_t PERIOD_BETWEEN_FLASH_LOGS_MS = 10000; // 10s between logs to flash

constexpr uint32_t TELEMETRY_DEFAULT_LOGGING_RATE_MS = 100; // Default logging delay for telemetry task
constexpr uint32_t TELEMETRY_MINIMUM_LOG_PERIOD_MS = 20; // (1000/20 = 50hz) The minimum log period / max log rate

/************************************
 * TYPEDEFS
 ************************************/

/************************************
 * CLASS DEFINITIONS
 ************************************/
/**
 * @brief Schedules state and sensor telemetry requests.
 *
 * This task is available for application use but is not initialized by the
 * current run_main() task list.
 */
class TelemetryTask : public Task
{
public:
    static TelemetryTask& Inst() {
        static TelemetryTask inst;
        return inst;
    }

    /** @brief Creates and starts the telemetry task. */
    void InitTask();

protected:
    /** @brief Static FreeRTOS entry point forwarding to the singleton instance. */
    static void RunTask(void* pvParams) { TelemetryTask::Inst().Run(pvParams); } // Static Task Interface, passes control to the instance Run();

    /** @brief Processes queued requests and schedules telemetry sequences. */
    void Run(void * pvParams); // Main run code

    /** @brief Applies a task command, such as a logging-period change. */
    void HandleCommand(Command& cm);

    /** @brief Requests state, sensor, and status telemetry for one cycle. */
    void RunLogSequence();

    /** @brief Requests sensor samples for the current telemetry cycle. */
    void RequestSample();

    /** @brief Requests sensor transmissions for the current telemetry cycle. */
    void RequestTransmit();

    /** @brief Hook for board-specific drain/MEV status reporting. */
    void SendDrainMEVStatus();

private:
    // Private Functions
    TelemetryTask();        // Private constructor
    TelemetryTask(const TelemetryTask&);                        // Prevent copy-construction
    TelemetryTask& operator=(const TelemetryTask&);            // Prevent assignment

    // Private Variables
    uint32_t loggingDelayMs;
    uint16_t numNonFlashLogs_;
    uint16_t numNonControlLogs_;
};

/************************************
 * FUNCTION DECLARATIONS
 ************************************/

#endif /* TELEMETRYTASK_HPP_ */
