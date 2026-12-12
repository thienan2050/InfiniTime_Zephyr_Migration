#pragma once
#include <zephyr/kernel.h>
#include "buttonhandler/ButtonActions.h"
#include "systemtask/SystemTask.h"
/* Zephyr replace FreeRTOS middleware*/
// #include <FreeRTOS.h>
// #include <timers.h>

namespace Pinetime {
  namespace System {
    class SystemTask;
  }
  namespace Controllers {
    class ButtonHandler {
    public:
      enum class Events : uint8_t { Press, Release, Timer };
      void Init(Pinetime::System::SystemTask* systemTask);
      ButtonActions HandleEvent(Events event);

    private:
      enum class States : uint8_t { Idle, Pressed, Holding, LongHeld };
      int64_t releaseTime = 0;
      struct k_timer buttonTimer;
      bool buttonPressed = false;
      States state = States::Idle;
    };
  }
}
