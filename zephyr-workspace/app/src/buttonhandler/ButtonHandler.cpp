#include "buttonhandler/ButtonHandler.h"


using namespace Pinetime::Controllers;

void ButtonTimerCallback(struct k_timer* xTimer) {
  auto* sysTask = static_cast<Pinetime::System::SystemTask*>(k_timer_user_data_get(xTimer));
  sysTask->PushMessage(Pinetime::System::Messages::HandleButtonTimerEvent);
}

void ButtonHandler::Init(Pinetime::System::SystemTask* systemTask) {
  /* Zephyr replaces FreeRTOS middleware*/
  // buttonTimer = xTimerCreate("buttonTimer", pdMS_TO_TICKS(200), pdFALSE, systemTask, ButtonTimerCallback);
  k_timer_init(&buttonTimer, ButtonTimerCallback, NULL);
  k_timer_user_data_set(&buttonTimer, systemTask);
}

ButtonActions ButtonHandler::HandleEvent(Events event) {
  static constexpr uint32_t doubleClickTime = 230;
  static constexpr uint32_t longPressTime = 400;
  static constexpr uint32_t longerPressTime = 2000;

  if (event == Events::Press) {
    buttonPressed = true;
  } else if (event == Events::Release) {
    // releaseTime = xTaskGetTickCount(); // FreeRTOS middleware
    releaseTime = k_uptime_get();
    buttonPressed = false;
  }

  switch (state) {
    case States::Idle:
      if (event == Events::Press) {
        // xTimerChangePeriod(buttonTimer, doubleClickTime, 0);
        // xTimerStart(buttonTimer, 0);
        k_timer_start(&buttonTimer, K_MSEC(doubleClickTime), K_NO_WAIT);
        state = States::Pressed;
      }
      break;
    case States::Pressed:
      if (event == Events::Press) {
        // if (xTaskGetTickCount() - releaseTime < doubleClickTime) {
        //   xTimerStop(buttonTimer, 0);
        if ((k_uptime_get() - releaseTime) < static_cast<int64_t>(doubleClickTime)) {
          k_timer_stop(&buttonTimer);
          state = States::Idle;
          return ButtonActions::DoubleClick;
        }
      } else if (event == Events::Release) {
        // xTimerChangePeriod(buttonTimer, doubleClickTime, 0);
        // xTimerStart(buttonTimer, 0);
        k_timer_start(&buttonTimer, K_MSEC(doubleClickTime), K_NO_WAIT);
      } else if (event == Events::Timer) {
        if (buttonPressed) {
          // xTimerChangePeriod(buttonTimer, longPressTime - doubleClickTime, 0);
          // xTimerStart(buttonTimer, 0);
          k_timer_start(&buttonTimer, K_MSEC(longPressTime - doubleClickTime), K_NO_WAIT);
          state = States::Holding;
        } else {
          state = States::Idle;
          return ButtonActions::Click;
        }
      }
      break;
    case States::Holding:
      if (event == Events::Release) {
        // xTimerStop(buttonTimer, 0);
        k_timer_stop(&buttonTimer);
        state = States::Idle;
        return ButtonActions::Click;
      } else if (event == Events::Timer) {
        // xTimerChangePeriod(buttonTimer, longerPressTime - longPressTime - doubleClickTime, 0);
        // xTimerStart(buttonTimer, 0);
        k_timer_start(&buttonTimer, K_MSEC(longerPressTime - longPressTime - doubleClickTime), K_NO_WAIT);
        state = States::LongHeld;
        return ButtonActions::LongPress;
      }
      break;
    case States::LongHeld:
      if (event == Events::Release) {
        // xTimerStop(buttonTimer, 0);
        k_timer_stop(&buttonTimer);
        state = States::Idle;
      } else if (event == Events::Timer) {
        state = States::Idle;
        return ButtonActions::LongerPress;
      }
      break;
  }
  return ButtonActions::None;
}
