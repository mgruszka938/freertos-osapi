# FreeRTOS OSAPI

A small C++ wrapper around FreeRTOS that I wrote for the Operating Systems for Embedded Systems course at university. Threads, mutexes and semaphores sit behind OS-independent interfaces, so application code doesn't call the FreeRTOS C API directly.

It runs on an STM32F429ZI and is set up as an STM32CubeIDE project using FreeRTOS and the STM32 HAL.

## What's included

- `osapi::Thread`: subclass it and implement `job()`. You can run, join with a timeout, suspend and resume a thread, change its priority, and read its state, name and stack usage.
- `osapi::MortalThread`: a thread split into `begin()`, `loop()` and `end()`. Calling `kill()` stops the loop and lets `end()` run.
- `osapi::Mutex` and `osapi::RecursiveMutex`, with `lock(timeout)` and `unlock()`.
- `osapi::Semaphore`, a counting semaphore with `acquire(timeout)` and `release()`.
- `osapi::getSystemTime()`, which returns the current tick count.

## Layout

```
osapi/              OS-independent interfaces + osapi.h umbrella header
osapi/freertos/     FreeRTOS implementation
osapi_test/         CUnit test suite (threads, mutexes, semaphores, mortal threads)
Core/               STM32CubeMX-generated application code
Drivers/, Middlewares/, CUnit/   HAL, CMSIS, FreeRTOS and CUnit sources
```

## Usage

Define `OSAPI_USE_FREERTOS`, add `osapi/` to the include path, and include `osapi.h`:

```cpp
#include "osapi.h"

class Blinker : public osapi::Thread {
public:
    Blinker() : Thread(2, 512, osapi::JOINABLE, "blinker") {}
private:
    void job() override {
        for (int i = 0; i < 10; ++i) {
            // toggle an LED...
            sleep(100);
        }
    }
};

Blinker t;
t.run();
t.join(2000);
```

## Building and testing

Open the folder as a project in STM32CubeIDE, build the `Debug` configuration and flash it to the board. The CUnit tests in `osapi_test/` run at start-up and print their results with `printf` over SWO (ITM). You can read them in the IDE's SWV console.
