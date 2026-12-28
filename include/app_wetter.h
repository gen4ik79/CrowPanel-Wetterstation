#ifndef APP_WETTER_H
#define APP_WETTER_H

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <SD.h>
#include <string>
#include <RTClib.h>
#include <esp_sntp.h>
#include <time.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <Arduino_JSON.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lv_conf.h"
#include <lvgl.h>


struct wetter_data 
{
  tm zeit;
  int wetter_code;
  double temperatur;
  double humidity;
  double windspeed;
};

#define net_wetter_task_StackDepth 32768

void net_wetter_task(void *param);
void load_wetter_task(char * server);


#endif