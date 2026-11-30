/*
 * UARTProtoTask.hpp
 *
 *  Created on: May 20, 2026
 *      Author: Javier
 */

#ifndef LRBPROTOTASK_HPP_
#define LRBPROTOTASK_HPP_

/************************************
 * INCLUDES
 ************************************/
#include "ProtocolTask.hpp"
#include "Task.hpp"
#include "SystemDefines.hpp"
#include "UARTTask.hpp"

/************************************
 * MACROS AND DEFINES
 ************************************/

/************************************
 * TYPEDEFS
 ************************************/

/************************************
 * CLASS DEFINITIONS
 ************************************/
/**
 * @brief Handles LRB command, control, and telemetry protocol messages.
 *
 * This protocol-task implementation is available for use but is not
 * initialized by the current run_main() task list.
 */
class LRBProtocolTask : public ProtocolTask
{
public:
    static LRBProtocolTask& Inst() {
        static LRBProtocolTask inst;
        return inst;
    }

    /** @brief Creates and starts the LRB protocol task. */
    void InitTask();

    /**
     * @brief Sends a serialized protocol message using the base protocol task.
     * @param writeBuffer Serialized protobuf message.
     * @param msgId Protocol message identifier.
     */
    static void SendProtobufMessage(EmbeddedProto::WriteBufferFixedSize<DEFAULT_PROTOCOL_WRITE_BUFFER_SIZE>& writeBuffer, Proto::MessageID msgId)
    {
        Inst().ProtocolTask::SendProtobufMessage(writeBuffer, msgId);
    }

protected:
    /** @brief Static FreeRTOS entry point forwarding to the singleton instance. */
    static void RunTask(void* pvParams) { LRBProtocolTask::Inst().Run(pvParams); } // Static Task Interface, passes control to the instance Run();

    // These handlers will receive a buffer and size corresponding to a decoded message
    /** @brief Deserializes and handles an incoming command message. */
    void HandleProtobufCommandMessage(EmbeddedProto::ReadBufferFixedSize<PROTOCOL_RX_BUFFER_SZ_BYTES>& readBuffer);

    /** @brief Handles incoming control messages from the flight software bus. */
    void HandleProtobufControlMesssage(EmbeddedProto::ReadBufferFixedSize<PROTOCOL_RX_BUFFER_SZ_BYTES>& readBuffer);

    /** @brief Routes telemetry messages addressed to this board. */
    void HandleProtobufTelemetryMessage(EmbeddedProto::ReadBufferFixedSize<PROTOCOL_RX_BUFFER_SZ_BYTES>& readBuffer);

    // Member variables

private:
    LRBProtocolTask();        // Private constructor
    LRBProtocolTask(const LRBProtocolTask&);                        // Prevent copy-construction
    LRBProtocolTask& operator=(const LRBProtocolTask&);            // Prevent assignment
};

/************************************
 * FUNCTION DECLARATIONS
 ************************************/


#endif /* LRBPROTOTASK_HPP_ */
