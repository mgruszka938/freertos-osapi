# FreeRTOS OSAPI

A small object-oriented C++ wrapper around FreeRTOS, written for an Operating Systems for Embedded Systems university course. It hides the raw FreeRTOS C API behind OS-independent interfaces for threads, mutexes and semaphores.

Target: STM32F429ZI (STM32CubeIDE project, FreeRTOS + STM32 HAL).

## Features

- **`osapi::Thread`**: inherit and implement `job()`. Supports run, join (with timeout), suspend/resume, priority get/set, state, name and stack-usage queries.
- **`osapi::MortalThread`**: a thread with `begin()` / `loop()` / `end()` phases that can be stopped cleanly with `kill()`.
- **`osapi::Mutex`** and **`osapi::RecursiveMutex`**: `lock(timeout)` / `unlock()`.
- **`osapi::Semaphore`**: counting semaphore with `acquire(timeout)` / `release()`.
- **`osapi::getSystemTime()`**: current system tick count.

## Layout

```
osapi/              OS-independent interfaces + osapi.h umbrella header
osapi/freertos/     FreeRTOS implementation
osapi_test/         CUnit test suite (threads, mutexes, semaphores, mortal threads)
Core/               STM32CubeMX-generated application code
Drivers/, Middlewares/, CUnit/   HAL, CMSIS, FreeRTOS and CUnit sources
```

## Usage

Define `OSAPI_USE_FREERTOS` and add `osapi/` to the include path, then:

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

Open the folder as a project in STM32CubeIDE, build the `Debug` configuration and flash it to the board. The CUnit test suite in `osapi_test/` runs on start-up and prints its results via `printf` over SWO (ITM), so you can read them in the IDE's SWV console.
