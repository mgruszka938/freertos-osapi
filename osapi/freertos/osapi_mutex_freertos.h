#ifndef OSAPI_MUTEX_FREERTOS_H
#define OSAPI_MUTEX_FREERTOS_H

#include "osapi_mutex_interface.h"
#include "FreeRTOS.h"
#include "semphr.h"

namespace osapi {

class Mutex : public MutexInterface {
    public:
        SemaphoreHandle_t mutex = nullptr;

        Mutex() {
            mutex = xSemaphoreCreateMutex();
        }

        virtual ~Mutex() {
            if (mutex != nullptr) {
                vSemaphoreDelete(mutex);
            }
        }

        virtual bool lock(unsigned int timeout) override {
            if (mutex == nullptr) {
                return false;
            }
            return xSemaphoreTake(mutex, pdMS_TO_TICKS(timeout)) == pdTRUE;
        }

        virtual void unlock () override {
            if (mutex != nullptr) {
                xSemaphoreGive(mutex);
            }
        }
};

} // namespace osapi

#endif