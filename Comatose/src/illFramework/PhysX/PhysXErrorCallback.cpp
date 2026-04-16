#include "PhysXErrorCallback.h"
#include "../Logging/logging.h"

inline void setHigherMessageLevel(illLogging::LogDestination::MessageLevel& dest, illLogging::LogDestination::MessageLevel source) {
    if(source > dest) {
        dest = source;
    }
}

namespace illPhysX {

void PhysXErrorCallback::reportError(physx::PxErrorCode::Enum code, const char *  message, const char *  file, int line) {
    std::string logMessage = "PhysX: ";

    illLogging::LogDestination::MessageLevel severity = illLogging::LogDestination::MessageLevel::MT_INFO;

    if(code & physx::PxErrorCode::eDEBUG_INFO) {
        logMessage += "DEBUG_INFO ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_INFO);
    }

    if(code & physx::PxErrorCode::eDEBUG_WARNING) {
        logMessage += "DEBUG_WARNING ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_ERROR);
    }

    if(code & physx::PxErrorCode::eINVALID_PARAMETER) {
        logMessage += "INVALID_PARAMETER ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_FATAL);
    }

    if(code & physx::PxErrorCode::eINVALID_OPERATION) {
        logMessage += "INVALID_OPERATION ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_FATAL);
    }

    if(code & physx::PxErrorCode::eOUT_OF_MEMORY) {
        logMessage += "OUT_OF_MEMORY ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_FATAL);
    }

    if(code & physx::PxErrorCode::eINTERNAL_ERROR) {
        logMessage += "INTERNAL_ERROR ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_FATAL);
    }

    if(code & physx::PxErrorCode::eABORT) {
        logMessage += "ABORT ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_FATAL);
    }

    if(code & physx::PxErrorCode::ePERF_WARNING) {
        logMessage += "PERF_WARNING ";
        setHigherMessageLevel(severity, illLogging::LogDestination::MessageLevel::MT_ERROR);
    }
    
    illLogging::logger->printMessage(file, line, severity, formatString("%s: %s", logMessage.c_str(), message).c_str());
}

}