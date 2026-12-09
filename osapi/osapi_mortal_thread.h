#ifndef OSAPI_MORTAL_THREAD_H
#define OSAPI_MORTAL_THREAD_H

#include "osapi_thread_interface.h"

namespace osapi {
	class MortalThread : public Thread
	{
	public:
		MortalThread(int priority, unsigned int stackSize, const char* name = "unnamed") : Thread(priority, stackSize, JOINABLE, name) {
			killSignal = 0;
		}

		virtual ~MortalThread() {
			;
		}

		/** Sends termination signal to the thread. */
		void kill() {
			killSignal = 1;
		}

	protected:
		virtual void begin() = 0;

		virtual void loop() = 0;

		virtual void end() = 0;

	private:
		sig_atomic_t killSignal;

		/** Implementation of the job method */
		virtual void job(void) {
			begin();
			while (killSignal == 0) {
				loop();
			}
			end();
		}
	};
}
#endif // OSAPI_MORTAL_THREAD_H
