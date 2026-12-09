#ifndef OSAPI_SEMAPHORE_INTERFACE_H
#define OSAPI_SEMAPHORE_INTERFACE_H

namespace osapi {

/** Base interface for all semaphores. */
class SemaphoreInterface
{
    public:

        /** Virtual destructor required to properly destroy derived class objects. */
        virtual ~SemaphoreInterface() { }

        /** Acquires the semaphore, lowering its count. In case the semaphore value is zero it blocks the calling thread until semaphore is released
         *  or a given timeout occurr.
         *  @param[in] timeout maximum number of milliseconds allowed to block the calling thread while waiting for semaphore
         *  @retval true if the semaphore was successfully acquired
         *  @retval false if the semaphore was not acquired within the given time
         */
        virtual bool acquire(unsigned int timeout) = 0;

        /** Releases (increments) the semaphore */
        virtual void release() = 0;

};

} // namespace osapi

#endif // OSAPI_SEMAPHORE_INTERFACE_H
