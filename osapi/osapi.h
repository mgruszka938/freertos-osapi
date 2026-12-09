#ifndef OSAPI_H
#define OSAPI_H

// check if any operating system was selected
#if (!defined OSAPI_USE_FREERTOS) 
#error "Unable to select operating system for OSAPI. Provide a compiler definition: OSAPI_USE_FREERTOS"
#endif

#include <csignal>
#include <cstring>

#ifdef OSAPI_USE_FREERTOS
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#endif

#include "osapi_mutex_interface.h"
#include "osapi_semaphore_interface.h"
#include "osapi_thread_interface.h"

#ifdef OSAPI_USE_FREERTOS
// include FreeRTOS implementation
#include "freertos/osapi_mutex_freertos.h"
#include "freertos/osapi_recursive_mutex_freertos.h"
#include "freertos/osapi_semaphore_freertos.h"
#include "freertos/osapi_thread_freertos.h"
#endif

#include "osapi_mortal_thread.h"

namespace osapi {

/**
 * This system-related function returns the number of system ticks
 * elapsed since the system was started.
 *
 * @return current value of the system tick counter
 */
unsigned int getSystemTime();

} // namespace osapi

#endif // OSAPI_H
