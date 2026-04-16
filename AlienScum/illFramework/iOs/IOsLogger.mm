#include <cstdio>
#include "IOsLogger.h"

namespace illIOs {
void IOsLogger::printMessage(illLogging::LogDestination::MessageLevel messageLevel, const char * message) {
    printf("%s\n", message);
}
}

