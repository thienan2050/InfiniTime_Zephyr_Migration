/*
 * Copyright (c) 2026 Bui Thien An
 *
 * SPDX-License-Identifier: Apache-2.0
 */

/* Zephyr headers */
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/linker/sections.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/printk.h>

/* C++ headers */
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "systemtask/Messages.h"
// #include "components/battery/BatteryController.h"
// #include "components/ble/BleController.h"
// #include "components/ble/NotificationManager.h"
// #include "components/brightness/BrightnessController.h"
// #include "components/motor/MotorController.h"
#include "components/datetime/DateTimeController.h"
// #include "components/heartrate/HeartRateController.h"
// #include "components/stopwatch/StopWatchController.h"
// #include "components/fs/FS.h"
// #include "drivers/Spi.h"
// #include "drivers/SpiMaster.h"
// #include "drivers/SpiNorFlash.h"
// #include "drivers/St7789.h"
// #include "drivers/TwiMaster.h"
// #include "drivers/Cst816s.h"
// #include "drivers/PinMap.h"
#include "systemtask/SystemTask.h"
// #include "touchhandler/TouchHandler.h"
#include "buttonhandler/ButtonHandler.h"

LOG_MODULE_REGISTER(app, CONFIG_LOG_DEFAULT_LEVEL);

__noinit uint32_t NoInit_MagicWord;
__noinit std::chrono::time_point<std::chrono::system_clock, std::chrono::nanoseconds> NoInit_BackUpTime;

static const struct gpio_dt_spec touchLCD_IO = GPIO_DT_SPEC_GET(DT_NODELABEL(lcdtouch_dts), gpios);
static const struct gpio_dt_spec charger_IO = GPIO_DT_SPEC_GET(DT_NODELABEL(chargerdetect_dts), gpios);
static const struct gpio_dt_spec homeButton_IO = GPIO_DT_SPEC_GET(DT_NODELABEL(homebutton_dts), gpios);
static const struct gpio_dt_spec homeButtonEnable_IO = GPIO_DT_SPEC_GET(DT_NODELABEL(homebuttonenable_dts), gpios);

static struct gpio_callback touchLCD_cb_data;
static struct gpio_callback chargeDC_cb_data;
static struct gpio_callback homeButton_cb_data;

/*static APIs - Timer expiry for ISR*/
static void powerPresentTimerExpiry(struct k_timer *timer);
static void homeButtonTimerExpiry(struct k_timer *timer);
Pinetime::Controllers::DateTime dateTimeController {};
Pinetime::Applications::DisplayApp displayApp{
                                            //   lcd,
                                            //   touchPanel,
                                            //   batteryController,
                                            //   bleController,
                                              dateTimeController
                                            //   watchdog,
                                            //   notificationManager,
                                            //   heartRateController,
                                            //   settingsController,
                                            //   motorController,
                                            //   motionController,
                                            //   stopWatchController,
                                            //   alarmController,
                                            //   brightnessController,
                                            //   touchHandler,
                                            //   fs,
                                            //   spiNorFlash
};
static Pinetime::Controllers::ButtonHandler buttonHandler;

Pinetime::System::SystemTask systemTask(dateTimeController, displayApp,buttonHandler);

/*Timer for power charger and home button*/
K_TIMER_DEFINE(powerPresentTimer, powerPresentTimerExpiry, NULL);
K_TIMER_DEFINE(btn_debounce_timer, homeButtonTimerExpiry, NULL);

/*After debounce time, this function is called*/
static void powerPresentTimerExpiry(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    if (gpio_pin_get_dt(&charger_IO) >= 0)
    {
        systemTask.PushMessage(Pinetime::System::Messages::OnChargingEvent);
    }
}

/*After debounce time, this function is called*/
static void homeButtonTimerExpiry(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    if (gpio_pin_get_dt(&homeButton_IO) >= 0)
    {
        if(gpio_pin_get_dt(&homeButton_IO) == 0) {
            systemTask.IsInactive = false;
        }
        systemTask.PushMessage(Pinetime::System::Messages::HandleButtonEvent);
    }
}

/*No need to debounce for cst816s*/
static void touchLCD_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(cb);
    ARG_UNUSED(pins);
    systemTask.PushMessage(Pinetime::System::Messages::OnTouchEvent);
}

/*Handler ISR for power present*/
static void chargeDC_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(cb);
    ARG_UNUSED(pins);

    /*Check power present after 30ms to get rid of debounce*/
    k_timer_start(&powerPresentTimer, K_MSEC(30), K_NO_WAIT);
}

/*Handler ISR for home button ISR*/
static void homeButton_isr(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(cb);
    ARG_UNUSED(pins);
    k_timer_start(&btn_debounce_timer, K_MSEC(10), K_NO_WAIT);
}

int init_gpio_interrupts(void)
{
    int ret;

    if (!gpio_is_ready_dt(&touchLCD_IO) || !gpio_is_ready_dt(&charger_IO) || !gpio_is_ready_dt(&homeButton_IO) || !gpio_is_ready_dt(&homeButtonEnable_IO))
    {
        return -ENODEV;
    }

    ret = gpio_pin_configure_dt(&touchLCD_IO, GPIO_INPUT);
    if (ret < 0)
    {
        return ret;
    }

    ret = gpio_pin_configure_dt(&charger_IO, GPIO_INPUT);
    if (ret < 0)
    {
        return ret;
    }

    ret = gpio_pin_configure_dt(&homeButtonEnable_IO, GPIO_OUTPUT);
    if (ret < 0)
    {
        return ret;
    }
    ret = gpio_pin_set_dt(&homeButtonEnable_IO, 1);
    if (ret < 0)
    {
        return ret;
    }

    ret = gpio_pin_configure_dt(&homeButton_IO, GPIO_INPUT);
    if (ret < 0)
    {
        return ret;
    }

    gpio_init_callback(&touchLCD_cb_data, touchLCD_isr, BIT(touchLCD_IO.pin));
    ret = gpio_add_callback(touchLCD_IO.port, &touchLCD_cb_data);
    if (ret < 0)
    {
        return ret;
    }
    ret = gpio_pin_interrupt_configure_dt(&touchLCD_IO, GPIO_INT_EDGE_TO_ACTIVE);
    if (ret < 0)
    {
        return ret;
    }

    gpio_init_callback(&chargeDC_cb_data, chargeDC_isr, BIT(charger_IO.pin));
    ret = gpio_add_callback(charger_IO.port, &chargeDC_cb_data);
    if (ret < 0)
    {
        return ret;
    }
    ret = gpio_pin_interrupt_configure_dt(&charger_IO, GPIO_INT_EDGE_BOTH);
    if (ret < 0)
    {
        return ret;
    }

    gpio_init_callback(&homeButton_cb_data, homeButton_isr, BIT(homeButton_IO.pin));
    ret = gpio_add_callback(homeButton_IO.port, &homeButton_cb_data);
    if (ret < 0)
    {
        return ret;
    }
    ret = gpio_pin_interrupt_configure_dt(&homeButton_IO, GPIO_INT_EDGE_BOTH);
    if (ret < 0)
    {
        return ret;
    }

    return 0;
}

int main(void)
{
    int ret = init_gpio_interrupts();
    if (ret < 0) {
        printk("init_gpio_interrupts failed: %d\n", ret);
        return 0;
    }
    
    printk("GPIO interrupts & ButtonHandler ready\n");
    systemTask.Start();
    return 0;
}
