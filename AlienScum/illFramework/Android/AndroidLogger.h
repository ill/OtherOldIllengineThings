/*
 * AndroidLogger.h
 *
 *  Created on: Dec 11, 2012
 *      Author: Ilya
 */

#ifndef ILL_ANDROIDLOGGER_H_
#define ILL_ANDROIDLOGGER_H_

#include "../Logging/LogDestination.h"

namespace illAndroid {

class AndroidLogger : public illLogging::LogDestination {
public:
    AndroidLogger()
        : illLogging::LogDestination()
    {}

    virtual ~AndroidLogger() {}

    void printMessage(illLogging::LogDestination::MessageLevel messageLevel, const char * message);
};

}

#endif /* ANDROIDLOGGER_H_ */
