#ifndef OSAPI_RECURSIVE_MUTEX_FREERTOS_H
#define OSAPI_RECURSIVE_MUTEX_FREERTOS_H

#include "osapi_mutex_interface.h"
#include "FreeRTOS.h"
#include "semphr.h"

namespace osapi {

class RecursiveMutex : public MutexInterface {
    public:
        SemaphoreHandle_t mutex = nullptr;

        RecursiveMutex() {
            mutex = xSemaphoreCreateRecursiveMutex();
        }

        virtual ~RecursiveMutex() {
            if (mutex != nullptr) {
                vSemaphoreDelete(mutex);
            }
        }

        virtual bool lock(unsigned int timeout) override {
            if (mutex == nullptr) {
                return false;
            }
            return xSemaphoreTakeRecursive(mutex, pdMS_TO_TICKS(timeout)) == pdTRUE;
        }

        virtual void unlock () override {
            if (mutex != nullptr) {
                xSemaphoreGiveRecursive(mutex);
            }
        }
};

} // namespace osapi

#endif
