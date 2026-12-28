#ifndef APP_WETT_ANZ
#define APP_WETT_ANZ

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
#include "app_wetter.h"

#define wettanz_task_StackDepth 16384


void load_wetteranzeigetask(void);


#endif