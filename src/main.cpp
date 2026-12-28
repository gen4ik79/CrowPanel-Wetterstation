
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Wire.h>
#include <string>
#include <RTClib.h>
#include <esp_sntp.h>
#include <time.h>

#include <WiFi.h>


#include "esp_lcd_panel_rgb.h"
#include "esp_lcd_panel_ops.h"

#include <SensirionI2cSht3x.h>


#include <HTTPClient.h>
#include <Arduino_JSON.h>




#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#include "lv_conf.h"
#include <lvgl.h>


#include "esp_heap_caps.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_rgb.h"

#include <esp_cache.h>



#include "board.h"
#include "app_wetter.h"
#include "app_background.h"
#include "app_uhr.h"
#include "app_wett_anz.h"







uint8_t timeSynced=0;

static esp_lcd_panel_handle_t rgb_panel = nullptr;

SPIClass sdSPI(HSPI);

RTC_PCF8563 rtc;

SensirionI2cSht3x sensor_sht3x;

extern const lv_font_t DSEG7ModernBold;

//LV_IMAGE_DECLARE(wallpaper); // Defined in your converted C file


//QueueHandle_t Pictures_Queue;
QueueHandle_t wetter_Queue;

//wetter_data weterdaten[5]={0};


static SemaphoreHandle_t vsync_sem = nullptr;

static char wifi_ssid[32];
static char wifi_pass[63];
static char ntp_server0[32];
static char ntp_server1[32];
static char ntp_server2[32];
static char ntp_timeZone[32];
//static char wetter_server[512];



void ntptime_to_rtc(void)
{
  struct tm timeinfo;
  //timeSynced = true;
  //Serial.println("NTP-Zeit erfolgreich synchronisiert!");
  while (!getLocalTime(&timeinfo)) {
      //Serial.print(".");
    }
  rtc.adjust(DateTime(timeinfo.tm_year +1900, timeinfo.tm_mon +1, timeinfo.tm_mday, timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec));
}



// Callback-Funktion: Wird bei jedem erfolgreichen NTP-Sync ausgeführt
void onTimeSync(struct timeval *t) {
  timeSynced=1;
}





void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  esp_lcd_panel_draw_bitmap(rgb_panel, 0, 0, LCD_H_RES, LCD_V_RES, px_map);
  xSemaphoreGive(vsync_sem);
  xSemaphoreTake(vsync_sem, pdMS_TO_TICKS(50));
  lv_display_flush_ready(disp);
}




static bool IRAM_ATTR on_rgb_vsync(esp_lcd_panel_handle_t panel,
                                  const esp_lcd_rgb_panel_event_data_t *event_data,
                                  void *user_ctx) {
  BaseType_t task_woken = pdFALSE;
  xSemaphoreGiveFromISR(vsync_sem, &task_woken);
  return task_woken == pdTRUE;
}


void init_rgb_lcd(void)
{

  vsync_sem = xSemaphoreCreateBinary();
  if (vsync_sem == nullptr) {
    Serial.println("Failed to create RGB VSYNC semaphore");
    abort();
  }


  esp_lcd_rgb_panel_config_t panel_config = {};
  panel_config.clk_src = LCD_CLK_SRC_DEFAULT;
  panel_config.timings.pclk_hz = 16000000;
  panel_config.timings.h_res = LCD_H_RES;
  panel_config.timings.v_res = LCD_V_RES;
  panel_config.timings.hsync_pulse_width = 4;
  panel_config.timings.hsync_back_porch = 8;
  panel_config.timings.hsync_front_porch = 8;
  panel_config.timings.vsync_pulse_width = 4;
  panel_config.timings.vsync_back_porch = 8;
  panel_config.timings.vsync_front_porch = 8;
  panel_config.timings.flags.hsync_idle_low = 0;
  panel_config.timings.flags.vsync_idle_low = 0;
  panel_config.timings.flags.pclk_active_neg = 1;
  panel_config.timings.flags.pclk_idle_high = 1;
  panel_config.data_width = 16;
  //panel_config.bits_per_pixel = 16;
  panel_config.in_color_format= LCD_COLOR_FMT_RGB565;
  panel_config.num_fbs = 2;
  // Keep the active scan data in internal SRAM while the RGB DMA is reading
  // PSRAM framebuffers. Without bounce lines, a LVGL redraw can contend with
  // scan-out and produce the horizontal block/line corruption seen on screen.
  panel_config.bounce_buffer_size_px = LCD_H_RES * 20;
  panel_config.dma_burst_size = 64;
  panel_config.hsync_gpio_num = GPIO_NUM_40;
  panel_config.vsync_gpio_num = GPIO_NUM_41;
  panel_config.de_gpio_num = GPIO_NUM_42;
  panel_config.pclk_gpio_num = GPIO_NUM_39;
  panel_config.disp_gpio_num = GPIO_NUM_NC;
  const gpio_num_t rgb_pins[16] = {GPIO_NUM_21, GPIO_NUM_47, GPIO_NUM_48, GPIO_NUM_45, GPIO_NUM_38, GPIO_NUM_9, GPIO_NUM_10, GPIO_NUM_11,
                            GPIO_NUM_12, GPIO_NUM_13, GPIO_NUM_14, GPIO_NUM_7, GPIO_NUM_17, GPIO_NUM_18, GPIO_NUM_3, GPIO_NUM_46};
  for (int i = 0; i < 16; ++i) {
    panel_config.data_gpio_nums[i] = rgb_pins[i];
  }
  panel_config.flags.fb_in_psram = 1;
  panel_config.flags.bb_invalidate_cache = 1;

  ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &rgb_panel));
  esp_lcd_rgb_panel_event_callbacks_t callbacks = {};
  //callbacks.on_vsync = on_rgb_vsync;
  callbacks.on_frame_buf_complete = on_rgb_vsync;

  ESP_ERROR_CHECK(esp_lcd_rgb_panel_register_event_callbacks(rgb_panel, &callbacks, nullptr));
  ESP_ERROR_CHECK(esp_lcd_panel_reset(rgb_panel));
  ESP_ERROR_CHECK(esp_lcd_panel_init(rgb_panel));
}





void rgb_lcd_lvgl_init(void)
{
  lv_init();
  //lv_tick_set_cb(my_tick_get_cb);
  lv_tick_set_cb([]() -> uint32_t { return millis(); });


  constexpr size_t frame_buffer_size = LCD_H_RES * LCD_V_RES * sizeof(uint16_t);
  void *frame_buffer_1 = nullptr;
  void *frame_buffer_2 = nullptr;
  //void *frame_buffer_3 = nullptr;
  ESP_ERROR_CHECK(esp_lcd_rgb_panel_get_frame_buffer(rgb_panel, 2, &frame_buffer_1, &frame_buffer_2));
  memset(frame_buffer_1, 0, frame_buffer_size);
  memset(frame_buffer_2, 0, frame_buffer_size);
  //memset(frame_buffer_3, 0, frame_buffer_size);

  lv_display_t *display = lv_display_create(LCD_H_RES, LCD_V_RES);
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_flush_cb(display, my_disp_flush);
  //lv_display_set_buffers(display, frame_buffer_1, frame_buffer_2,
  //                       frame_buffer_size, LV_DISPLAY_RENDER_MODE_DIRECT);
  // nullptr
  lv_display_set_buffers(display, frame_buffer_1, frame_buffer_2,
                         frame_buffer_size, LV_DISPLAY_RENDER_MODE_FULL);
}












static const char* taskStateName(eTaskState state) {
  switch (state) {
    case eRunning:   return "Running";
    case eReady:     return "Ready";
    case eBlocked:   return "Blocked";
    case eSuspended: return "Suspended";
    case eDeleted:   return "Deleted";
    default:         return "Invalid";
  }
}




void json_string_copy(char * buff_c,JSONVar json )
{
  
  if(JSON.typeof(json) == "string") 
  {
    String jsonString = JSON.stringify(json);
    strlcpy(buff_c, json , jsonString.length() + 1);
  }
}
void json_to_wetter(char * buff_c,JSONVar json,char * wetter_server )
{
  
  if(JSON.typeof(json["weterserverPath"]) == "string") 
  {
    String jsonString = JSON.stringify(json["weterserverPath"]);
    strlcpy(buff_c, json["weterserverPath"] , jsonString.length() + 1);
  }

  if(JSON.typeof(json["latitude"]) == "string") 
  {
    strcat(wetter_server,"?latitude=");
    strcat(wetter_server,json["latitude"]);
  }


  if(JSON.typeof(json["longitude"]) == "string") 
  {
    strcat(wetter_server,"&longitude=");
    strcat(wetter_server,json["longitude"]);
  }

  if(JSON.typeof(json["timezone"]) == "string") 
  {
    strcat(wetter_server,"&timezone=");
    strcat(wetter_server,json["timezone"]);
  }

  if(JSON.typeof(json["timeformat"]) == "string") 
  {
    strcat(wetter_server,"&timeformat=");
    strcat(wetter_server,json["timeformat"]);
  }

  if(JSON.typeof(json["current"]) == "string") 
  {
    strcat(wetter_server,"&current=");
    strcat(wetter_server,json["current"]);
  }
  if(JSON.typeof(json["hourly"]) == "string") 
  {
    strcat(wetter_server,"&hourly=");
    strcat(wetter_server,json["hourly"]);
    
  }

}


void setup() 
{
  char buff[1024];
  uint16_t pnt=0;
  char wetter_server[512];

  Serial.begin(115200);
  Serial.println("Elecrow CrowPanel Advance 7");
  Serial.println("Start I2C");
  Wire.begin(15, 16);

  board_start_hardware();
  Serial.println("Start LCD");
  init_rgb_lcd();

  Serial.println("LVGL Start");
  rgb_lcd_lvgl_init();



  if (!rtc.begin()) {
    Serial.println("Fehler: PCF8563 wurde nicht gefunden!");
    while (1) delay(10);
  }
  Serial.println("RTC Found");
  sprintf(buff,"%02d:%02d",rtc.now().hour(),rtc.now().minute());
  Serial.println(buff);

  // Prüfen, ob die Uhrzeit verloren ging (z. B. durch leere Batterie)
  if (rtc.lostPower()) {
    Serial.println("RTC hat Strom verloren, setze Zeit neu...");
  }


  Serial.println("SDCARD Start");
  SD.end();
  sdSPI.end();
  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  
  while(SD.begin(SD_CS, sdSPI, 40000000)==false)
  {
    Serial.print(".");
    delay(500);
  }

  Serial.printf("\nOK! Karte gemountet (Groesse: %llu MB)\n", SD.cardSize() / (1024ULL * 1024ULL));

  //listDir(SD, "/wallpaper", 0);

  Serial.println("OPEN /config.json");
  File f = SD.open("/config.json", FILE_READ);
  if (!f) 
  {
    Serial.println("No File");
    while(1)
    {
      Serial.print(".");
      delay(500);
    }
  }
  //String config;
  //config.reserve(f.size() + 1);
  pnt=0;
 
  while (f.available()) {
    buff[pnt]= (char)f.read();
    pnt++;
    if (pnt>1022) break;
  }
  f.close();
  buff[pnt]=0;


  JSONVar settings_json = JSON.parse(buff);
  if (JSON.typeof(settings_json) == "undefined") 
  {
    Serial.println("No File");
    while(1)
    {
      Serial.print(".");
      delay(500);
    }
  }



memset(wifi_ssid, 0, sizeof(wifi_ssid) - 1);
memset(wifi_pass, 0, sizeof(wifi_pass) - 1);
memset(ntp_server0, 0, sizeof(ntp_server0) - 1);
memset(ntp_server1, 0, sizeof(ntp_server1) - 1);
memset(ntp_server2, 0, sizeof(ntp_server2) - 1);
memset(ntp_timeZone, 0, sizeof(ntp_timeZone) - 1);
memset(wetter_server, 0, sizeof(wetter_server) - 1);


json_string_copy(wifi_ssid,settings_json["wifi"]["ssid"]);
json_string_copy(wifi_pass,settings_json["wifi"]["passwort"]);
json_string_copy(ntp_server0,settings_json["ntp"]["server"]);
json_string_copy(ntp_server1,settings_json["ntp"]["server1"]);
json_string_copy(ntp_server2,settings_json["ntp"]["server2"]);
json_string_copy(ntp_timeZone,settings_json["ntp"]["timeZone"]);
//json_string_copy(wetter_server,settings_json["wetter"]["weterserverPath"]);
json_to_wetter(wetter_server,settings_json["wetter"],wetter_server);







Serial.println(wifi_ssid);
Serial.println(wifi_pass);
Serial.println(ntp_server0);
Serial.println(ntp_server1);
Serial.println(ntp_server2);
Serial.println(ntp_timeZone);
Serial.println(wetter_server);



  Serial.println("WIFI Start");
  WiFi.begin(wifi_ssid, wifi_pass);
  while (WiFi.status() != WL_CONNECTED) 
  {
    delay(500);
    Serial.print(".");
    
  }
  Serial.println("");
  Serial.println("\nVerbunden!");
  Serial.print("IP-Adresse: ");
  Serial.println(WiFi.localIP());
  Serial.print("Signalstärke (RSSI): ");
  Serial.print(WiFi.RSSI());
  Serial.println(" dBm");
  Serial.print("NTP Server Start");
  sntp_set_time_sync_notification_cb(onTimeSync);
  configTzTime(ntp_timeZone, ntp_server0,ntp_server1,ntp_server2);




 
  



Serial.println("OS Start");

  

  size_t int_free    = heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  size_t int_largest = heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  size_t int_min     = heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  size_t psram_free  = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);

  Serial.printf("\n\n Mem Free:%i\n largest_free_block:%i\n minimum_free_size:%i\n PSRAm Free:%i\n\n",int_free,int_largest,int_min,psram_free);



//struct wetter_data

   wetter_Queue = xQueueCreate(1, sizeof(wetter_data) * 5);
  load_wetter_task(wetter_server);

  load_bmptask();
  load_uhrtask();
  load_wetteranzeigetask();

  // Pictures_Queue = xQueueCreate(1, sizeof(lv_image_dsc_t));
  







//net_wetter_task
  




  
  UBaseType_t taskCount = uxTaskGetNumberOfTasks();
  // Add a small buffer in case a task is created between the two calls
  UBaseType_t arraySize = taskCount + 4;

  TaskStatus_t* taskArray = (TaskStatus_t*)pvPortMalloc(arraySize * sizeof(TaskStatus_t));
  if (taskArray == nullptr) {
    Serial.println("pvPortMalloc failed");
    return;
  }

  configRUN_TIME_COUNTER_TYPE totalRunTime = 0;
  UBaseType_t filled = uxTaskGetSystemState(taskArray, arraySize, &totalRunTime);

  Serial.printf("Tasks: %u (total runtime ticks: %lu)\n",
                (unsigned int)filled,
                (unsigned long)totalRunTime);

  for (UBaseType_t i = 0; i < filled; i++) {
    const TaskStatus_t& t = taskArray[i];
    Serial.printf("%-16s | State: %-9s | Prio: %2u | MinFreeStack: %u\n",
                  t.pcTaskName,
                  taskStateName(t.eCurrentState),
                  (unsigned int)t.uxCurrentPriority,
                  (unsigned int)t.usStackHighWaterMark);
  }

  vPortFree(taskArray);

  Serial.println( "Setup done" );

}





int oldsec=0xFFFF;


void loop() 
{
  struct tm zeit;
  getLocalTime(&zeit, 5000);
  if(timeSynced)
  {
    timeSynced=0;
    ntptime_to_rtc();
  }
  if(oldsec!=zeit.tm_sec)
  {
    oldsec=zeit.tm_sec;
    // UBaseType_t taskCount = uxTaskGetNumberOfTasks();
    // // Add a small buffer in case a task is created between the two calls
    // UBaseType_t arraySize = taskCount + 4;

    // TaskStatus_t* taskArray = (TaskStatus_t*)pvPortMalloc(arraySize * sizeof(TaskStatus_t));
    // if (taskArray == nullptr) {
    //   Serial.println("pvPortMalloc failed");
    //   return;
    // }

    // configRUN_TIME_COUNTER_TYPE totalRunTime = 0;
    // UBaseType_t filled = uxTaskGetSystemState(taskArray, arraySize, &totalRunTime);

    // Serial.printf("Tasks: %u (total runtime ticks: %lu)\n",
    //               (unsigned int)filled,
    //               (unsigned long)totalRunTime);

    // for (UBaseType_t i = 0; i < filled; i++) {
    //   const TaskStatus_t& t = taskArray[i];
    //   Serial.printf("%-16s | State: %-9s | Prio: %2u | MinFreeStack: %u\n",
    //                 t.pcTaskName,
    //                 taskStateName(t.eCurrentState),
    //                 (unsigned int)t.uxCurrentPriority,
    //                 (unsigned int)t.usStackHighWaterMark);
    // }

    // vPortFree(taskArray);

  }

  if(WiFi.status() != WL_CONNECTED)
  {
    esp_sntp_stop();
    WiFi.begin(wifi_ssid, wifi_pass);
    while (WiFi.status() != WL_CONNECTED) 
    {
      delay(100);
    }
    sntp_set_time_sync_notification_cb(onTimeSync);
    configTzTime(ntp_timeZone, ntp_server0,ntp_server1,ntp_server2);

  }
  
  lv_lock();
    uint32_t wait_ms = lv_timer_handler();
    lv_unlock();
    if (wait_ms < 1) wait_ms = 1;
    if (wait_ms > 20) wait_ms = 20;
    vTaskDelay(pdMS_TO_TICKS(wait_ms));

  //vTaskDelay(pdMS_TO_TICKS(200));
 
}




// struct wetter_data wetter_daten_Queue[5]={0};
  // if (wetter_Queue != nullptr && xQueueReceive(wetter_Queue, &wetter_daten_Queue, 0) == pdTRUE) 
  // {
  //   Serial.printf("%02d:%02d %02d-%02d-%04d Wetter Code:%i Temp:%f Humi:%f\n",wetter_daten_Queue[0].zeit.tm_hour,
  //                                                                           wetter_daten_Queue[0].zeit.tm_min,
  //                                                                           wetter_daten_Queue[0].zeit.tm_mday, 
  //                                                                           wetter_daten_Queue[0].zeit.tm_mon,
  //                                                                           wetter_daten_Queue[0].zeit.tm_year,
  //                                                                           wetter_daten_Queue[0].wetter_code,
  //                                                                           wetter_daten_Queue[0].temperatur,
  //                                                                           wetter_daten_Queue[0].humidity);
    
  //   Serial.printf("%02d:%02d %02d-%02d-%04d Wetter Code:%i Temp:%f Humi:%f\n",wetter_daten_Queue[1].zeit.tm_hour,
  //                                                                           wetter_daten_Queue[1].zeit.tm_min,
  //                                                                           wetter_daten_Queue[1].zeit.tm_mday, 
  //                                                                           wetter_daten_Queue[1].zeit.tm_mon,
  //                                                                           wetter_daten_Queue[1].zeit.tm_year,
  //                                                                           wetter_daten_Queue[1].wetter_code,
  //                                                                           wetter_daten_Queue[1].temperatur,
  //                                                                           wetter_daten_Queue[1].humidity); 
                                                                            
  //   Serial.printf("%02d:%02d %02d-%02d-%04d Wetter Code:%i Temp:%f Humi:%f\n",wetter_daten_Queue[2].zeit.tm_hour,
  //                                                                           wetter_daten_Queue[2].zeit.tm_min,
  //                                                                           wetter_daten_Queue[2].zeit.tm_mday, 
  //                                                                           wetter_daten_Queue[2].zeit.tm_mon,
  //                                                                           wetter_daten_Queue[2].zeit.tm_year,
  //                                                                           wetter_daten_Queue[2].wetter_code,
  //                                                                           wetter_daten_Queue[2].temperatur,
  //                                                                           wetter_daten_Queue[2].humidity);   

  //   Serial.printf("%02d:%02d %02d-%02d-%04d Wetter Code:%i Temp:%f Humi:%f\n",wetter_daten_Queue[3].zeit.tm_hour,
  //                                                                           wetter_daten_Queue[3].zeit.tm_min,
  //                                                                           wetter_daten_Queue[3].zeit.tm_mday, 
  //                                                                           wetter_daten_Queue[3].zeit.tm_mon,
  //                                                                           wetter_daten_Queue[3].zeit.tm_year,
  //                                                                           wetter_daten_Queue[3].wetter_code,
  //                                                                           wetter_daten_Queue[3].temperatur,
  //                                                                           wetter_daten_Queue[3].humidity);  


  //   Serial.printf("%02d:%02d %02d-%02d-%04d Wetter Code:%i Temp:%f Humi:%f\n",wetter_daten_Queue[4].zeit.tm_hour,
  //                                                                           wetter_daten_Queue[4].zeit.tm_min,
  //                                                                           wetter_daten_Queue[4].zeit.tm_mday, 
  //                                                                           wetter_daten_Queue[4].zeit.tm_mon,
  //                                                                           wetter_daten_Queue[4].zeit.tm_year,
  //                                                                           wetter_daten_Queue[4].wetter_code,
  //                                                                           wetter_daten_Queue[4].temperatur,
  //                                                                           wetter_daten_Queue[4].humidity);                                                                        

  // }  


















































































































//   lcd.init();
//   // backbuffer.setPsram(true);
//   // backbuffer.setColorDepth(16); // RGB565 passend zum Panel
//   // backbuffer.createSprite(lcd.width(), lcd.height());


//   //lcd.initDMA();
//   lcd.fillScreen(background_color);

//   if (!lcd._touch_instance.init()) {
//     Serial.println("Failed to initialize GT911 touch controller");
//   }
//   // 5. Text & Rahmen zeichnen
//   lcd.setTextColor(TFT_WHITE, background_color);
//   lcd.setTextSize(3);
//   lcd.setCursor(0, 0);
//   lcd.println("Elecrow CrowPanel Advance 7");
  


//   lv_init();
//   lv_tick_set_cb([]() -> uint32_t { return millis(); });

//   //static constexpr uint32_t kWidth  = 800;
//   //static constexpr uint32_t kHeight = 480;

//   size_t buf_bytes = LCD_H_RES * LCD_V_RES * sizeof(uint16_t); // 40 Zeilen pro Puffer
//   //uint8_t *buf1 = (uint8_t *)heap_caps_malloc(buf_bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
//   //uint8_t *buf2 = (uint8_t *)heap_caps_malloc(buf_bytes, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);

//   uint8_t* buf1 = lcd._bus_instance.getDMABuffer(0);
//   //uint16_t* buf = static_cast<uint16_t*>(sprite.getBuffer());
//   //uint8_t* buf1 = static_cast<uint8_t*>(backbuffer.getBuffer());

//   lv_display_t *disp = lv_display_create(800, 480);
//   lv_display_set_color_format(disp,LV_COLOR_FORMAT_RGB565_SWAPPED);// LV_COLOR_FORMAT_RGB565);LV_COLOR_FORMAT_RGB565_SWAPPED
//   lv_display_set_flush_cb(disp, flushRgb);
//   lv_display_set_buffers(disp, buf1, nullptr, buf_bytes, LV_DISPLAY_RENDER_MODE_DIRECT);//LV_DISPLAY_RENDER_MODE_PARTIAL
  
  

//   lv_indev_t *indev = lv_indev_create();
//   lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
//   lv_indev_set_read_cb(indev, my_touchpad_read);



//   delay(100);



// Externe und Internen Sensors
      //ext_sensor_Queue
      // if (ext_sensor_Queue != nullptr && xQueueReceive(ext_sensor_Queue, &ext_sensor_data, 0) == pdTRUE) 
      // {
      //   //Serial.printf("(%u Bytes) %s\n", static_cast<unsigned>(received.len), received.data);
      //   sprintf(buff,"%s +++ %0.1f°C %0.1f%%rh +++ Intern:%0.1f°C %0.1f%%rh",ext_sensor_data.model.c_str(),ext_sensor_data.temperature_C,ext_sensor_data.humidity,t,h);
      //   lv_label_set_text(label_Wetter_sensors, buff);
      // }











//static esp_lcd_panel_handle_t rgb_panel = nullptr;
//static SemaphoreHandle_t vsync_sem = nullptr;

// static bool IRAM_ATTR on_rgb_vsync(esp_lcd_panel_handle_t panel,
//                                   const esp_lcd_rgb_panel_event_data_t *event_data,
//                                   void *user_ctx) {
//   BaseType_t task_woken = pdFALSE;
//   xSemaphoreGiveFromISR(vsync_sem, &task_woken);
//   return task_woken == pdTRUE;
// }




 // table_Wetter_Tag =lv_table_create(lv_screen_active());
  // lv_obj_set_style_text_font(table_Wetter_Tag, &lv_font_montserrat_14, LV_PART_MAIN);
  // lv_obj_set_style_bg_color(table_Wetter_Tag, lv_color_make(0x0, 0x0, 0x0), LV_PART_MAIN);
  // lv_obj_set_style_bg_opa(table_Wetter_Tag, LV_OPA_COVER, LV_PART_MAIN);
  // lv_obj_set_style_text_color(table_Wetter_Tag, lv_color_hex(0xFFFFFF), LV_PART_MAIN );//| LV_STATE_DEFAULT);
  // lv_obj_set_pos(table_Wetter_Tag, 0, 220);
  // lv_obj_set_size(table_Wetter_Tag, 800, 260);

  // lv_table_set_row_count(table_Wetter_Tag, 1);
  // lv_table_set_column_count(table_Wetter_Tag, 7);
  //   lv_obj_set_align(table_Wetter_Tag, LV_ALIGN_CENTER);
  //   aktuele_zeit = rtc.now();
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 0, buff);
  
  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 1, buff);

  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 2, buff);

  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 3, buff);

  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 4, buff);

  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 5, buff);

  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 5, buff);

  //   aktuele_zeit=aktuele_zeit + TimeSpan(1, 0, 0, 0);
  //   sprintf(buff,"%2d.%2d",aktuele_zeit.day(),aktuele_zeit.month(),aktuele_zeit.year());
  //   lv_table_set_cell_value(table_Wetter_Tag, 0, 5, buff);


    //lv_obj_center(label);














// void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
//   // In DIRECT mode LVGL can report several dirty areas for one frame.  The
//   // framebuffer must be presented only after the last area is complete.
//   if (lv_display_flush_is_last(disp)) {
//     // Discard an old VSYNC notification, request the framebuffer switch, then
//     // wait until the LCD controller reaches the next vertical blanking edge.
//     xSemaphoreTake(vsync_sem, 0);
//     esp_err_t err = esp_lcd_panel_draw_bitmap(
//         rgb_panel, 0, 0, LCD_H_RES, LCD_V_RES, px_map);
//     if (err == ESP_OK) {
//       xSemaphoreTake(vsync_sem, pdMS_TO_TICKS(100));
//     }
//   }
//   lv_display_flush_ready(disp);
// }





// static void daten_task(void *param) {

// /*Create a Tab view object*/
//     lv_obj_t * tabview;
//     tabview = lv_tabview_create(lv_screen_active());
//     lv_obj_set_style_text_font(tabview, &lv_font_montserrat_14, LV_PART_MAIN);
//     lv_obj_set_pos(tabview, 0, 250);
//     lv_obj_set_size(tabview, 800, 240);
//     lv_obj_set_style_bg_color(tabview, lv_color_hex(0xB0B0B0), LV_PART_MAIN);
//     lv_obj_set_style_bg_opa(tabview, LV_OPA_COVER, LV_PART_MAIN);
//     /*Add 3 tabs (the tabs are page (lv_page) and can be scrolled*/
//     lv_obj_t * tab1 = lv_tabview_add_tab(tabview, "Ein Tag");
//     lv_obj_t * tab2 = lv_tabview_add_tab(tabview, "Eine Woch");
//     lv_obj_t * tab3 = lv_tabview_add_tab(tabview, "Ein Monat");

//     /*Add content to the tabs*/
//     lv_obj_t * label = lv_label_create(tab1);
//     lv_label_set_text(label, "This the first tab\n\n"
//                       "If the content\n"
//                       "of a tab\n"
//                       "becomes too\n"
//                       "longer\n"
//                       "than the\n"
//                       "container\n"
//                       "then it\n"
//                       "automatically\n"
//                       "becomes\n"
//                       "scrollable.\n"
//                       "\n"
//                       "\n"
//                       "\n"
//                       "Can you see it?");

//     label = lv_label_create(tab2);
//     lv_label_set_text(label, "Second tab");

//     label = lv_label_create(tab3);
//     lv_label_set_text(label, "Third tab");

//     lv_obj_scroll_to_view_recursive(label, LV_ANIM_ON);
//     for (;;) {
//     vTaskDelay(pdMS_TO_TICKS(100));
  
//   }

// }



// static void uhr_task(void *param) 
// {
//   (void)param;
//   char buff[100];
  

//   // 4. "Hello World"-Label mittig auf dem aktiven Screen anlegen
    
//     lv_obj_set_style_text_font(label_Stunde_Hi, &lv_font_digital, LV_PART_MAIN);
//     lv_obj_set_pos(label_Stunde_Hi, 0, 0);
//     lv_obj_set_size(label_Stunde_Hi, 800, 250);
//     lv_obj_set_style_bg_color(label_Stunde_Hi, lv_color_hex(0xA0A0A0), LV_PART_MAIN);
//     lv_obj_set_style_bg_opa(label_Stunde_Hi, LV_OPA_COVER, LV_PART_MAIN);
//     sprintf(buff,"%02d:%02d",rtc.now().hour(),rtc.now().minute());
//       lv_label_set_text(label_Stunde_Hi, buff);
//     lv_obj_set_style_text_align(label_Stunde_Hi, LV_TEXT_ALIGN_RIGHT, 0);

    

//     //lv_obj_center(label);
//   for (;;) {
    

//     if(minute_old!=rtc.now().minute())
//     {
//       minute_old=rtc.now().minute();
//       sprintf(buff,"%02d:%02d",rtc.now().hour(),rtc.now().minute());
//       lv_label_set_text(label_Stunde_Hi, buff);

//     }
    
//     vTaskDelay(pdMS_TO_TICKS(100));
//   }
// }






 // xTaskCreatePinnedToCore(
  //     uhr_task,
  //     "uhr_task",
  //     1024,
  //     nullptr,
  //     1,
  //     nullptr,
  //     0 // Core 0; leave Core 1 free for Arduino loop() if needed
  // );

  // xTaskCreatePinnedToCore(
  //     daten_task,
  //     "daten_task",
  //     24576,
  //     nullptr,
  //     1,
  //     nullptr,
  //     0 // Core 0; leave Core 1 free for Arduino loop() if needed
  // );



/*
vsync_sem = xSemaphoreCreateBinary();
  if (vsync_sem == nullptr) {
    Serial.println("Failed to create RGB VSYNC semaphore");
    abort();
  }
esp_lcd_rgb_panel_config_t panel_config = {};
  panel_config.clk_src = LCD_CLK_SRC_DEFAULT;
  panel_config.timings.pclk_hz = 18000000;
  panel_config.timings.h_res = LCD_H_RES;
  panel_config.timings.v_res = LCD_V_RES;
  panel_config.timings.hsync_pulse_width = 4;
  panel_config.timings.hsync_back_porch = 8;
  panel_config.timings.hsync_front_porch = 8;
  panel_config.timings.vsync_pulse_width = 4;
  panel_config.timings.vsync_back_porch = 8;
  panel_config.timings.vsync_front_porch = 8;
  panel_config.timings.flags.hsync_idle_low = 0;
  panel_config.timings.flags.vsync_idle_low = 0;
  panel_config.timings.flags.pclk_active_neg = 1;
  panel_config.timings.flags.pclk_idle_high = 1;
  panel_config.data_width = 16;
  //panel_config.bits_per_pixel = 16;

  panel_config.in_color_format = LCD_COLOR_FMT_RGB565;
  panel_config.out_color_format = LCD_COLOR_FMT_RGB565;
  
  panel_config.num_fbs = 2;
  // Keep the active scan data in internal SRAM while the RGB DMA is reading
  // PSRAM framebuffers. Without bounce lines, a LVGL redraw can contend with
  // scan-out and produce the horizontal block/line corruption seen on screen.
  panel_config.bounce_buffer_size_px = LCD_H_RES * 20;
  panel_config.dma_burst_size = 64;
  panel_config.hsync_gpio_num = GPIO_NUM_40;
  panel_config.vsync_gpio_num = GPIO_NUM_41;
  panel_config.de_gpio_num = GPIO_NUM_42;
  panel_config.pclk_gpio_num = GPIO_NUM_39;
  panel_config.disp_gpio_num = GPIO_NUM_NC;
  const gpio_num_t rgb_pins[16] = {GPIO_NUM_21, GPIO_NUM_47, GPIO_NUM_48, GPIO_NUM_45, GPIO_NUM_38, GPIO_NUM_9, GPIO_NUM_10, GPIO_NUM_11,
                            GPIO_NUM_12, GPIO_NUM_13, GPIO_NUM_14, GPIO_NUM_7, GPIO_NUM_17, GPIO_NUM_18, GPIO_NUM_3, GPIO_NUM_46};
  for (int i = 0; i < 16; ++i) {
    panel_config.data_gpio_nums[i] = rgb_pins[i];
  }
  panel_config.flags.fb_in_psram = 1;
  panel_config.flags.bb_invalidate_cache = 1;

  ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&panel_config, &rgb_panel));
  esp_lcd_rgb_panel_event_callbacks_t callbacks = {};
  callbacks.on_vsync = on_rgb_vsync;
  ESP_ERROR_CHECK(
      esp_lcd_rgb_panel_register_event_callbacks(rgb_panel, &callbacks, nullptr));
  ESP_ERROR_CHECK(esp_lcd_panel_reset(rgb_panel));
  ESP_ERROR_CHECK(esp_lcd_panel_init(rgb_panel));
lv_init();
  lv_tick_set_cb(my_tick_get_cb);

  constexpr size_t frame_buffer_size = LCD_H_RES * LCD_V_RES * sizeof(uint16_t);
  void *frame_buffer_1 = nullptr;
  void *frame_buffer_2 = nullptr;
  // // ESP_ERROR_CHECK(esp_lcd_rgb_panel_get_frame_buffer(
  // //     rgb_panel, 2, &frame_buffer_1, &frame_buffer_2));
  // memset(frame_buffer_1, 0, frame_buffer_size);
  // memset(frame_buffer_2, 0, frame_buffer_size);

  lv_display_t *display = lv_display_create(LCD_H_RES, LCD_V_RES);
  lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
  lv_display_set_flush_cb(display, flushRgb);
  lv_display_set_buffers(display, frame_buffer_1, frame_buffer_2,
                         frame_buffer_size, LV_DISPLAY_RENDER_MODE_DIRECT);
*/

// // 4. Display initialisieren
  // lcd.init();
  // lcd.initDMA();
  // lcd.fillScreen(background_color);

  // // 5. Text & Rahmen zeichnen
  // lcd.setTextColor(TFT_WHITE, background_color);
  // lcd.setTextSize(3);
  // lcd.setCursor(0, 0);
  // lcd.println("Elecrow CrowPanel Advance 7");

  // //RTC initialisieren
  // lcd.println("Start RTC");
  // if (!rtc.begin()) {
  //   Serial.println("Fehler: PCF8563 wurde nicht gefunden!");
  //   lcd.println("Fehler: PCF8563 wurde nicht gefunden!");
  //   while (1) delay(100);
  // }
  // Serial.println("RTC Found");
  // // Prüfen, ob die Uhrzeit verloren ging (z. B. durch leere Batterie)
  // if (rtc.lostPower()) {
  //   Serial.println("RTC hat Strom verloren, setze Zeit neu...");
  //   lcd.println("RTC hat Strom verloren, setze Zeit neu...");
  //   char text[] = "DD.MM.YYYY - hh:mm:ss";
  //   Serial.println(rtc.now().toString(text));
  // }  
  // lcd.println("Starte Funk 433.92 MHZ");
  // //Initialize transceiver and callback
  // rf.initReceiver(RF_MODULE_GDO0, RF_MODULE_FREQUENCY);
  // rf.setCallback(rtl_433_Callback, messageBuffer, JSON_MSG_BUFFER);
  // rf.enableReceiver();
















  //   lv_obj_set_style_bg_color(label_Time, lv_color_make(0x0, 0x0, 0x0), LV_PART_MAIN);
//   lv_obj_set_style_bg_opa(label_Time,LV_OPA_70 , LV_PART_MAIN);//LV_OPA_70  LV_OPA_COVER
//   //lv_obj_set_style_bg_opa(label, LV_OPA_50, LV_PART_MAIN);
//   lv_obj_set_style_text_color(label_Time, lv_color_hex(0xFFFFFF), LV_PART_MAIN );//| LV_STATE_DEFAULT);
  
//   /* Pill / rounded corners */
// lv_obj_set_style_radius(label_Time, 20, LV_PART_MAIN);//LV_RADIUS_CIRCLE
// lv_obj_set_style_pad_hor(label_Time, 14, LV_PART_MAIN);
// lv_obj_set_style_pad_ver(label_Time, 6, LV_PART_MAIN);
//lv_obj_set_style_bg_color(label_Time,lv_color_make(0xA0, 0xA0, 0xA0) , LV_PART_MAIN);//LV_PALETTE_GREY lv_color_hex(0xAAA)
//lv_obj_set_style_bg_opa(label_Time, LV_OPA_COVER, LV_PART_MAIN);
// lv_obj_set_style_bg_color(label_Wetter_Jetz, lv_color_make(0x0, 0x0, 0x0), LV_PART_MAIN);
// lv_obj_set_style_bg_opa(label_Wetter_Jetz,LV_OPA_70 , LV_PART_MAIN);//LV_OPA_70  LV_OPA_COVER

// lv_obj_set_style_text_color(label_Wetter_Jetz, lv_color_hex(0xFFFFFF), LV_PART_MAIN );//| LV_STATE_DEFAULT);
  
//   /* Pill / rounded corners */
// lv_obj_set_style_radius(label_Wetter_Jetz, 20, LV_PART_MAIN);//LV_RADIUS_CIRCLE
// lv_obj_set_style_pad_hor(label_Wetter_Jetz, 14, LV_PART_MAIN);
// lv_obj_set_style_pad_ver(label_Wetter_Jetz, 6, LV_PART_MAIN);






















// struct RfPacket {
//   size_t len;
//   char data[JSON_MSG_BUFFER];
// };
// QueueHandle_t rfQueue;




/*
  Decoded JSON: 
  {"model":"inFactory-TH",
  "id":40,
  "channel":1,
  "battery_ok":1,
  "button":0,
  "temperature_C":18.5,
  "humidity":66,
  "mic":"CRC",
  "protocol":"inFactory, nor-tec, FreeTec NC-3982-913 temperature humidity sensor",
  "rssi":-19,
  "duration":748000,
  "time_ms":55177,
  "mhz":433.92}
  */

// struct ext_sensor {
//   String model;
//   char batt;
//   double temperature_C;
//   double humidity;

//   //char data[JSON_MSG_BUFFER];
// };
// QueueHandle_t ext_sensor_Queue;




//void rtl_433_Callback(char* message) 
// {
//   if (message == nullptr || rfQueue == nullptr) {
//     return;
//   }

//   RfPacket pkt{};
//   // Begrenzte Länge bestimmen, damit memcpy nie über das Pufferende liest oder schreibt
//   size_t msgLen = strnlen(message, JSON_MSG_BUFFER - 1);
//   memcpy(pkt.data, message, msgLen);
//   pkt.data[msgLen] = '\0';
//   pkt.len = msgLen;

//   xQueueSend(rfQueue, &pkt, 0);
  
//   //Serial.print("Decoded JSON: ");
//   //Serial.println(message);
//   // double t,h;

//   // JSONVar myObject = JSON.parse(message);
//   // t =myObject["temperature_C"];
//   // h =myObject["humidity"];
//   // Serial.print("Temp: ");
//   // Serial.println(temp_extern_sensor);
//   // Serial.print("Humy: ");
//   // Serial.println(hum_extern_sensor);

//   /*
//   Decoded JSON: 
//   {"model":"inFactory-TH",
//   "id":40,
//   "channel":1,
//   "battery_ok":1,
//   "button":0,
//   "temperature_C":18.5,
//   "humidity":66,
//   "mic":"CRC",
//   "protocol":"inFactory, nor-tec, FreeTec NC-3982-913 temperature humidity sensor",
//   "rssi":-19,
//   "duration":748000,
//   "time_ms":55177,
//   "mhz":433.92}
//   */


// }












  /*

    // JSONVar myObject = JSON.parse(message);
  // t =myObject["temperature_C"];
  // h =myObject["humidity"];
  // Serial.print("Temp: ");
  // Serial.println(temp_extern_sensor);
  // Serial.print("Humy: ");
  // Serial.println(hum_extern_sensor);

      struct ext_sensor {
    char model[124];
    char batt;
    double temperature_C;
    double humidity;
    
    char data[JSON_MSG_BUFFER];
  };
  QueueHandle_t ext_sensor_Queue;
    */
/*
  Decoded JSON: 
  {"model":"inFactory-TH",
  "id":40,
  "channel":1,
  "battery_ok":1,
  "button":0,
  "temperature_C":18.5,
  "humidity":66,
  "mic":"CRC",
  "protocol":"inFactory, nor-tec, FreeTec NC-3982-913 temperature humidity sensor",
  "rssi":-19,
  "duration":748000,
  "time_ms":55177,
  "mhz":433.92}
  */
 



  // //rf_task
// xTaskCreatePinnedToCore(
//       rf_task,
//       "rf_task",
//       16384,
//       nullptr,
//       2,
//       nullptr,
//       0 // Core 0; leave Core 1 free for Arduino loop() if needed
//   );


// static void rf_task(void *param) 
// {
//   (void)param;
//   rtl_433_ESP rf;
//   ext_sensor sensordata{};
//   RfPacket received{};
//   JSONVar myObject;

//    //Initialize transceiver and callback
//   rf.initReceiver(RF_MODULE_GDO0, RF_MODULE_FREQUENCY);
//   rf.setCallback(rtl_433_Callback, messageBuffer, JSON_MSG_BUFFER);
//   rf.enableReceiver();
//   for (;;) {
    
//     rf.loop();
    
//     if (rfQueue != nullptr && xQueueReceive(rfQueue, &received, 0) == pdTRUE) 
//     {
//       Serial.printf("(%u Bytes) %s\n", static_cast<unsigned>(received.len), received.data);
//       myObject = JSON.parse(received.data);
//       sensordata.temperature_C= myObject["temperature_C"];
//       sensordata.humidity=myObject["humidity"];
//       sensordata.batt=myObject["battery_ok"];
//       sensordata.model = (String) myObject["model"];

//       xQueueSend(ext_sensor_Queue, &sensordata, 0);
      
//     }
    
//     vTaskDelay(pdMS_TO_TICKS(5));
//   }
// }







// ext_sensor_Queue=xQueueCreate(5, sizeof(ext_sensor));
  // rfQueue = xQueueCreate(5, sizeof(RfPacket));



  //  Read touch
// void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data)
// {
//   data->state = LV_INDEV_STATE_REL;// The state of data existence when releasing the finger
//   lgfx::touch_point_t point;
//   if (lcd._touch_instance.getTouchRaw(&point, 1))
//   {
//     data->state = LV_INDEV_STATE_PR;

//     //  Set coordinates
//     data->point.x = point.x;
//     data->point.y = point.y;
//   }
// }
























// current_temp = myObject["current"]["temperature_2m"];
          // current_rh = myObject["current"]["relative_humidity_2m"];
          // current_wetter_code = myObject["current"]["weather_code"];//weather_code
          // current_time =(const char*) myObject["current"]["time"];
          //wetter_Queue = xQueueCreate(5, sizeof(wetter_data));
          
          // // Begrenzte Länge bestimmen, damit memcpy nie über das Pufferende liest oder schreibt
          // //size_t msgLen = strnlen(message, JSON_MSG_BUFFER - 1);
          // //memcpy(pkt.data, message, msgLen);
          // pkt.temperature=current_temp;
          // pkt.humidity = current_rh;
          // pkt.time=current_time;


          










// static void flushRgb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
//   uint32_t w = lv_area_get_width(area);
//   uint32_t h = lv_area_get_height(area);
  
//   //lcd.pushImage(area->x1, area->y1, w, h, reinterpret_cast<const uint16_t *>(px_map));
//   backbuffer.pushImage(area->x1, area->y1, w, h, reinterpret_cast<const uint16_t *>(px_map));
//   backbuffer.pushSprite(0, 0);
//   lv_display_flush_ready(disp);
// }






// static void flushRgb(lv_display_t* disp, const lv_area_t* area, uint8_t* px_map) {
//   // px_map ist identisch mit dem Hardware-Framebuffer von Bus_RGB (Pixel 0,0)
//   const int32_t y1 = area->y1;
//   const int32_t h  = area->y2 - area->y1 + 1;

//   uint16_t* dirtyStart = reinterpret_cast<uint16_t*>(px_map) + (y1 * LCD_H_RES);
//   const size_t dirtyBytes = static_cast<size_t>(h) * LCD_H_RES * sizeof(uint16_t);

//   // CPU-Cache (DCache) für die geänderten Zeilen ins PSRAM zurückschreiben,
//   // damit der LCD-DMA sofort die aktuellen Pixel liest
//   esp_cache_msync(dirtyStart, dirtyBytes,
//                   ESP_CACHE_MSYNC_FLAG_DIR_C2M | ESP_CACHE_MSYNC_FLAG_UNALIGNED);

//   //backbuffer.pushSprite(0, 0);
//   lv_display_flush_ready(disp);
// }























/*
LV_IMAGE_DECLARE(WMO00);
LV_IMAGE_DECLARE(WMO01);
LV_IMAGE_DECLARE(WMO02);
LV_IMAGE_DECLARE(WMO03);
LV_IMAGE_DECLARE(WMO45);
LV_IMAGE_DECLARE(WMO48);
LV_IMAGE_DECLARE(WMO51);
LV_IMAGE_DECLARE(WMO53);
LV_IMAGE_DECLARE(WMO55);
LV_IMAGE_DECLARE(WMO71);
LV_IMAGE_DECLARE(WMO75);
LV_IMAGE_DECLARE(WMO80);
LV_IMAGE_DECLARE(WMO82);
LV_IMAGE_DECLARE(WMO95);
LV_IMAGE_DECLARE(WMO96);
*/



/*
• 0–3 (Himmel & Bewölkung): 0 klar/sonnig, 1 überwiegend klar/sonnig, 2 teils bewölkt, 3 bedeckt.
• 45, 48 (Nebel): Nebel bzw. Nebel mit Reifablagerung (Sichtbehinderung, je nach Quelle auch über 30er-Gruppen abgebildet).
• 51, 53, 55 (Nieselregen): leichter, mäßiger und starker Nieselregen (nicht gefrierend).
• 56, 57 (Gefrierender Nieselregen): leichter sowie mäßiger bis starker gefrierender Nieselregen (Glatteisgefahr).
• 61, 63, 65 (Regen): leichter, mäßiger und starker Regen.
• 66, 67 (Gefrierender Regen): leichter sowie mäßiger/starker gefrierender Regen.
• 71, 73, 75 (Schneefall): leichter, mäßiger und starker Schneefall.
• 77 (Schneegriesel / Eissternchen): feine Eiskörner bzw. Schneegriesel.
• 80, 81, 82 (Regenschauer): leichte, mäßige und starke Schauer.
• 85, 86 (Schneeschauer): leichte sowie mäßige bis starke Schneeschauer.
• 95, 96, 99 (Gewitter): Gewitter (leicht/mäßig ohne Hagel), Gewitter mit Hagel (leicht/mäßig bzw. stark).
*/










/*
static const lv_image_dsc_t * wetter_icons[] =  { &WMO00,//0
                                                  &WMO01,//1
                                                  &WMO02,//2
                                                  &WMO03,//3
                                                  &WMO45,//4
                                                  &WMO48,//5
                                                  &WMO51,//6
                                                  &WMO53,//7
                                                  &WMO55,//8
                        
                                                  &WMO56,//9
                                                  &WMO57,//10
                                                  &WMO61,//11
                                                  &WMO63,//12
                                                  &WMO65,//13
                                                  &WMO66,//14
                                                  &WMO67,//15
                                                  &WMO71,//16
                                                  &WMO73,//17
                                                  &WMO75,//18
                                                  &WMO77,//19
                                                  &WMO80,//20
                                                  &WMO81,//21
                                                  &WMO82,//22
                                                  &WMO85,//23
                                                  &WMO86,//24
                                                  &WMO95,//25
                                                  &WMO96,//26
                                                  &WMO99,//27
                                                  &WMONOIMAGE//28

*/











