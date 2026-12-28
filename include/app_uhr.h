#ifndef UHR_APP_H
#define UHR_APP_H




#include <Arduino.h>
#include <string>

#include <SPI.h>
#include <Wire.h>

#include <RTClib.h>

#include <time.h>



#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_panel_ops.h"

#include <SensirionI2cSht3x.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "lv_conf.h"
#include <lvgl.h>


#include "esp_heap_caps.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"

#include <esp_cache.h>
#include "iso8601.h"


#define uhr_task_StackDepth 16384

static void uhr_task(void *param);
void load_uhrtask(void);





#endif