cmake_minimum_required(VERSION 3.13.1)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(InfiniTime_Zephyr C CXX)

set(NORDIC_SDK_PATH /Users/an.bui-thien/Downloads/nRF5_SDK_15.3.0_59ac345)

target_include_directories(app PRIVATE 
    src 
    src/systemtask 
    src/buttonhandler
    src/touchhandler
    src/components
    src/components/date
    src/displayapp
    src/utility
    src/displayapp/screens
    ${NORDIC_SDK_PATH}/modules/nrfx/drivers/include
    ${NORDIC_SDK_PATH}/modules/nrfx/hal
    ${NORDIC_SDK_PATH}/components/libraries/util
    ${NORDIC_SDK_PATH}/components
    ${NORDIC_SDK_PATH}/components/softdevice/s112/headers
    ${NORDIC_SDK_PATH}/external/freertos/source/include
    )


target_sources(app PRIVATE
    src/main.cpp
    src/systemtask/SystemTask.cpp
    src/buttonhandler/ButtonHandler.cpp
    # src/components/settings/Settings.cpp
    src/components/datetime/DateTimeController.cpp
    src/displayapp/DisplayApp.cpp
    src/displayapp/screens/Error.cpp
    src/displayapp/screens/WatchFaceDigital.cpp
)
