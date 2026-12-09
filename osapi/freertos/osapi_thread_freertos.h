#ifndef OSAPI_THREAD_FREERTOS_H
#define OSAPI_THREAD_FREERTOS_H

#include "osapi_thread_interface.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

namespace osapi {

constexpr int normalPriority = 3;

/** Thread interface implementation for FreeRTOS. */
class Thread : public ThreadInterface
{
	public:
		int priority;
		unsigned int stackSize;
		Joinable joinability;
		const char* threadName;
		TaskHandle_t taskHandle = nullptr;
		SemaphoreHandle_t semaphore = nullptr;

		static void threadFunction(void* argument){
			Thread* osapiThreadObject = reinterpret_cast<Thread*>(argument);
			if (osapiThreadObject) {

				osapiThreadObject->job();
				osapiThreadObject->taskHandle = nullptr;

				if (osapiThreadObject->semaphore != nullptr){
					xSemaphoreGive(osapiThreadObject->semaphore);
				}
			}
			vTaskDelete(NULL);
		}

        /** Thread constructor.
         *  @param[in] priority thread priority
         *  @param[in] stackSize thread stack size in bytes
         *  @param[in] isJoinable decides if the thread supports join operation or not
         *  @param[in] name optional thread name
         */
        Thread(int priority, unsigned int stackSize, Joinable joinable, const char* name = "unnamed")
        : 	priority(priority),
			stackSize(stackSize),
			joinability(joinable),
			threadName(name),
	        taskHandle(nullptr),
			semaphore(nullptr){

        	if (joinability == JOINABLE){
        		semaphore = xSemaphoreCreateBinary();
        	}
        }

        /** Virtual destructor required to properly destroy derived class objects. */
        virtual ~Thread() {
		if (semaphore != nullptr){
        		vSemaphoreDelete(semaphore);
        		semaphore = nullptr;
			}
        }

        /** Runs the thread.
        *  @retval true if the thread was started successfully, 
        *  @retval false if the thread was not started successfully, or the thread was already running
        */
        virtual bool run() override {
        	if (taskHandle != nullptr){
        		return false;
        	}

        	BaseType_t result = xTaskCreate(
        			threadFunction,			// job
					threadName,			// thread name
					stackSize / sizeof(StackType_t),			// stack size
					this,					// parameter
					priority,				// priority
					&taskHandle);			// handle

        	return result == pdPASS;
        }


        /** Waits for the thread to finish executing, with a given timeout.
         *  @param timeout[in] number of milliseconds to wait for the thread to finish executing
         *  @retval true if the thread was successfully joined in the given time
         *  @retval false if the thread was not joined within the given time or the thread is not joinable at all
         */
        virtual bool join(unsigned int timeout) override {
        	if (joinability != JOINABLE || semaphore == nullptr){
        		return false;
        	}
        	return xSemaphoreTake(semaphore, pdMS_TO_TICKS(timeout)) == pdTRUE;
        }

        /** Checks, if the thread is joinable.
         *  @retval true if the thread is joinable
         *  @retval false if the thread is not joinable
         */
        virtual bool isJoinable() override {
        	return joinability == JOINABLE;
        }

        /** Suspends thread execution.
         *  @retval true if the thread was suspended successfully
         *  @retval false if the thread was not suspended for some reason
         */
        virtual bool suspend() override {
        	if (taskHandle == nullptr){
        		return false;
        	}
        	vTaskSuspend(taskHandle);
        	return true;
	}

        /** Resumes thread execution.
         *  @retval true if the thread was resumed successfully
         *  @retval false if the thread was not resumed for some reason
         */
        virtual bool resume() override {
       		if (taskHandle == nullptr){
       			return false;
       		}
       		vTaskResume(taskHandle);
       		return true;
        }

        /** Sets thread priority
         *  @param[in] priority new thread priority
         *  @retval true if the priority for the thread was set successfully
         *  @retval false if the priority for the thread was not set successfully for some reason
         */
        virtual bool setPriority(int priority) override {
        	if (taskHandle == nullptr){
        		return false;
        	}
        	vTaskPrioritySet(taskHandle, priority);
        	return true;
        }

        /** Gets the thread priority
         *  @return current thread priority
         */
        virtual int getPriority() override {
        	if (taskHandle == nullptr){
        		return 0;
        	}
        	return static_cast<int>(uxTaskPriorityGet(taskHandle));
        }

        /** Gets thread name
         *  @return name of the thread
         */
        virtual const char* getName() override {
        	return threadName;
        }

        /** Gets the current state of the thread
         *  @return current state of the thread
         */
        virtual ThreadState getState() override {
        	if (taskHandle == nullptr){
        		return INACTIVE;
        	}

        	eTaskState state = eTaskGetState(taskHandle);
        	switch (state) {
        		case eRunning:		return RUNNING;
        		case eReady: 		return READY;
        		case eBlocked: 		return BLOCKED;
        		case eSuspended: 	return SUSPENDED;
        		case eDeleted: 		return INACTIVE;
        		default:			return UNKNOWN;
        	}
        }               

        /** Gets the total size of the stack assigned for this thread
         *  @return total stack size in number of bytes
         */
        virtual unsigned int getTotalStackSize() override {
        	return stackSize;
        }

        /** Gets the size of the used stack for this thread
         *  @return number of bytes used on the stack
         */
        virtual unsigned int getUsedStackSize() override {
        	if (taskHandle == nullptr){
        		return 0;
        	}
        	return stackSize - uxTaskGetStackHighWaterMark(taskHandle);
        }

    protected:

        /** Delays thread execution for a given time.
         *  @param time[in] number of milliseconds to delay thread execution
         */
        virtual void sleep(unsigned int time) override {
            vTaskDelay(pdMS_TO_TICKS(time));
        }

        void yield(){
        	taskYIELD();
        }

};

} // namespace osapi

#endif // OSAPI_THREAD_FREERTOS_H
