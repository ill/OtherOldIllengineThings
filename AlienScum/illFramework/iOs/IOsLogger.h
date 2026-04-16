#ifndef ILL_IOS_LOGGER_H_
#define ILL_IOS_LOGGER_H_

#include "Logging/LogDestination.h"

namespace illIOs {

class IOsLogger : public illLogging::LogDestination {
public:
    IOsLogger()
        : illLogging::LogDestination()
    {}

    virtual ~IOsLogger() {}

    void printMessage(illLogging::LogDestination::MessageLevel messageLevel, const char * message);
};

}

#endif
