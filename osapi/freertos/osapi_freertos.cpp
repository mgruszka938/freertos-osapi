#include "osapi.h"

namespace osapi {

/** Utility function to get current system time. */
unsigned int getSystemTime() {
    return xTaskGetTickCount();
}

} // namespace osapi

