#pragma once

#include <lvgl.h>
#include <chrono>
#include <cstdint>
#include <memory>
#include <optional>
#include "displayapp/screens/Screen.h"
#include "displayapp/Controllers.h"
// #include "components/datetime/DateTimeController.h"
// #include "components/ble/SimpleWeatherService.h"
// #include "components/ble/BleController.h"
// #include "displayapp/widgets/StatusIcons.h"
#include "utility/DirtyValue.h"
#include "displayapp/apps/Apps.h"


namespace Pinetime {
  namespace Controllers {
    // class Settings;
    // class Battery;
    // class Ble;
    // class AlarmController;
    // class NotificationManager;
    // class HeartRateController;
    // class MotionController;
  }

  namespace Applications {
    namespace Screens {

      class WatchFaceDigital : public Screen {
      public:
        WatchFaceDigital(
                        //  Controllers::DateTime& dateTimeController,
                        //  const Controllers::Battery& batteryController,
                        //  const Controllers::Ble& bleController,
                        //  const Controllers::AlarmController& alarmController,
                        //  Controllers::NotificationManager& notificationManager,
                        //  Controllers::Settings& settingsController,
                        //  Controllers::HeartRateController& heartRateController,
                        //  Controllers::MotionController& motionController,
                        //  Controllers::SimpleWeatherService& weather
                        );
        ~WatchFaceDigital() override;

        void Refresh() override;

      private:
        uint8_t displayedHour = -1;
        uint8_t displayedMinute = -1;

        Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::minutes>> currentDateTime {};
        Utility::DirtyValue<uint32_t> stepCount {};
        Utility::DirtyValue<uint8_t> heartbeat {};
        Utility::DirtyValue<bool> heartbeatRunning {};
        Utility::DirtyValue<bool> notificationState {};
        // Utility::DirtyValue<std::optional<Pinetime::Controllers::SimpleWeatherService::CurrentWeather>> currentWeather {};

        // Utility::DirtyValue<std::chrono::time_point<std::chrono::system_clock, std::chrono::days>> currentDate;

        lv_obj_t * ui_watch_analog = nullptr;
        lv_obj_t * ui_dots = nullptr;
        lv_obj_t * ui_WatchFaceAnalogBG = nullptr;
        lv_obj_t * ui_clock_group = nullptr;
        lv_obj_t * ui_min = nullptr;
        lv_obj_t * ui_hour = nullptr;
        lv_obj_t * ui_sec = nullptr;
        lv_obj_t * ui_dot = nullptr;


        // Controllers::DateTime& dateTimeController;
        // Controllers::NotificationManager& notificationManager;
        // Controllers::Settings& settingsController;
        // Controllers::HeartRateController& heartRateController;
        // Controllers::MotionController& motionController;
        // Controllers::SimpleWeatherService& weatherService;

        // lv_task_t* taskRefresh;
        lv_timer_t* taskRefresh = nullptr;
        // Widgets::StatusIcons statusIcons;
      };
    }

    template <>
    struct WatchFaceTraits<WatchFace::Digital> {
      static constexpr WatchFace watchFace = WatchFace::Digital;
      static constexpr const char* name = "Digital";

      static Screens::Screen* Create(AppControllers& controllers) {
        return new Screens::WatchFaceDigital(
                                            //  controllers.dateTimeController,
                                            //  controllers.batteryController,
                                            //  controllers.bleController,
                                            //  controllers.alarmController,
                                            //  controllers.notificationManager,
                                            //  controllers.settingsController,
                                            //  controllers.heartRateController,
                                            //  controllers.motionController,
                                            //  *controllers.weatherController
                                            );
      };

      // static bool IsAvailable(Pinetime::Controllers::FS& /*filesystem*/) {
      //   return true;
      // }
    };
  }
}
