/*
 * AndroidLogger.cpp
 *
 *  Created on: Dec 11, 2012
 *      Author: Ilya
 */

#include <android/log.h>

#include "AndroidLogger.h"

namespace illAndroid {
void AndroidLogger::printMessage(illLogging::LogDestination::MessageLevel messageLevel, const char * message) {
    switch(messageLevel) {
    case illLogging::LogDestination::MessageLevel::MT_INFO:
        __android_log_write(ANDROID_LOG_INFO, "illEngine", message);
        break;

    case illLogging::LogDestination::MessageLevel::MT_ERROR:
        __android_log_write(ANDROID_LOG_ERROR, "illEngine", message);
        break;

    case illLogging::LogDestination::MessageLevel::MT_FATAL:
        __android_log_write(ANDROID_LOG_FATAL, "illEngine", message);
        break;

    case illLogging::LogDestination::MessageLevel::MT_DEBUG:
        __android_log_write(ANDROID_LOG_DEBUG, "illEngine", message);
        break;
    }
}
}

