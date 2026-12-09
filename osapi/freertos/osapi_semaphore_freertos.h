#ifndef OSAPI_SEMAPHORE_FREERTOS_H
#define OSAPI_SEMAPHORE_FREERTOS_H

#include "osapi_semaphore_interface.h"
#include "FREERTOS.h"
#include "semphr.h"

namespace osapi {

class Semaphore : public SemaphoreInterface {
    public:
        SemaphoreHandle_t semaphore = nullptr;

        Semaphore(unsigned int initialCount, unsigned int maxCount) {
            semaphore = xSemaphoreCreateCounting(maxCount, initialCount);
        }

        virtual ~Semaphore() {
            if (semaphore != nullptr) {
                vSemaphoreDelete(semaphore);
            }
        }

        virtual bool acquire(unsigned int timeout) override {
            if (semaphore == nullptr) {
                return false;
            }
            return xSemaphoreTake(semaphore, pdMS_TO_TICKS(timeout)) == pdTRUE;
        }

        virtual void release() override {
            if (semaphore != nullptr) {
                xSemaphoreGive(semaphore);
            }
        }
};

} // namespace osapi

#endif // OSAPI_SEMAPHORE_FREERTOS_H
