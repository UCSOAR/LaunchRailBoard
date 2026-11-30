/*
 * LRBControlTask.hpp
 *
 *  Created on: May 20, 2026
 */

#ifndef LRBCONTROLTASK_HPP_
#define LRBCONTROLTASK_HPP_

/************************************
 * INCLUDES
 ************************************/
#include "Task.hpp"
#include "SystemDefines.hpp"

/************************************
 * MACROS AND DEFINES
 ************************************/
constexpr uint16_t LRB_CONTROL_TASK_RTOS_PRIORITY = 2;
constexpr uint16_t LRB_CONTROL_TASK_QUEUE_DEPTH_OBJS = 10;
constexpr uint16_t LRB_CONTROL_TASK_STACK_DEPTH_WORDS = 512;
constexpr uint16_t LRB_FLIGHT_TASK_BOOTUP_TELE_CYCLES = 20;

/************************************
 * TYPEDEFS
 ************************************/
 enum FlightTaskRequests
 {
 	FT_REQUEST_NONE = 0,
 	FT_REQUEST_TRANSMIT_STATE,	// Send the current state over the UART
 };

/************************************
 * CLASS DEFINITIONS
 ************************************/
/**
 * @brief Converts flight-state requests into LRB system-state messages.
 *
 * The task tracks the initial boot-state reports and queues each state through
 * CANBusTask. It must be initialized separately; run_main() does not currently
 * start it.
 */
class LRBControlTask : public Task
{
public:
    static LRBControlTask& Inst() {
        static LRBControlTask inst;
        return inst;
    }

    /** @brief Creates and starts the LRB control task. */
    void InitTask();

protected:
    /** @brief Static FreeRTOS entry point forwarding to the singleton instance. */
    static void RunTask(void* pvParams) { LRBControlTask::Inst().Run(pvParams); } // Static Task Interface, passes control to the instance Run();

    /** @brief Waits for flight-state requests and handles them. */
    void Run(void * pvParams); // Main run code

    /** @brief Dispatches a command received on the control-task queue. */
    void HandleCommand(Command& cm);

    /** @brief Queues the current startup or normal-operation state. */
    void SendRocketState();

private:
    // Private Functions
    LRBControlTask();        // Private constructor
    LRBControlTask(const LRBControlTask&);                        // Prevent copy-construction
    LRBControlTask& operator=(const LRBControlTask&);            // Prevent assignment

    // Private Variables
    uint16_t firstStateSent_;
};

#endif /* LRBCONTROLTASK_HPP_ */
