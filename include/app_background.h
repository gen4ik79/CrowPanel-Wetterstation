#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <SD.h>
#include <string>
#include <RTClib.h>
#include <esp_sntp.h>
#include <time.h>
#include <Arduino_JSON.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lv_conf.h"
#include <lvgl.h>


#define loadbmp_task_StackDepth 16384

void load_bmptask(void);

static void loadbmp_task(void *param);



#endif