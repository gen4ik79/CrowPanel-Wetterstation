#include "app_uhr.h"
#include "app_wetter.h"


extern QueueHandle_t wetter_Queue;

extern SensirionI2cSht3x sensor_sht3x;

const char wochenTage[7][3]={"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};

//const std::string weekDays[7]={"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
const char monateKurz[12][4] = {
  "Jan", "Feb", "Mar", "Apr",
  "Mai", "Jun", "Jul", "Aug",
  "Sep", "Okt", "Nov", "Dez"
};

extern "C" {
extern const lv_font_t DSEG7ModernBold;
}





void start_shtSensor(void)
{
  //Wire.begin();
  float t,h;
  sensor_sht3x.begin(Wire, SHT30_I2C_ADDR_44); // ggf. SHT31 / SHT35 oder ADDR_45 anpassen
  if (sensor_sht3x.measureSingleShot(REPEATABILITY_LOW, false, t, h) == 0) {
    //temp=t - 2.3;
    //hum=h + 3.5;
  }
  //
}

















static void uhr_task(void *param) 
{
  (void)param;
  char buff[254];
  char tim_iso[15];
  //String buff_s;
  //std::string buff_s ;
  uint8_t sekunde_old=0xff;
  uint8_t minute_old=0xff;
  uint8_t stunde_old=0xff;
  float t,h;
  //uint8_t bild_nummer=38;

  //DateTime plusEineStunde = rtc.now() + TimeSpan(0, 1, 0, 0);
  //DateTime aktuele_zeit;
  //DateTime verechnete_zeit;
  //wetter_data received{};
  //ext_sensor ext_sensor_data{};

  struct tm aktuele_zeit;




  //static lv_style_t style_badge;
  static lv_style_t style_UHR;


static lv_style_t style_info_label;

lv_obj_t *label_info= nullptr;
lv_obj_t *label_Time= nullptr;



lv_lock();
// Styles UHR
lv_style_init(&style_UHR);
lv_style_set_bg_opa(&style_UHR, LV_OPA_TRANSP);//LV_OPA_TRANSP  LV_OPA_10
lv_style_set_bg_color(&style_UHR, lv_color_hex(0x0000AA));
lv_style_set_radius(&style_UHR, 50);
lv_style_set_pad_hor(&style_UHR, 14);
lv_style_set_pad_ver(&style_UHR, 6);
lv_style_set_text_color(&style_UHR, lv_color_hex(0xffffff));
lv_style_set_text_font(&style_UHR, &DSEG7ModernBold);
lv_style_set_text_align(&style_UHR, LV_TEXT_ALIGN_CENTER);




// Styles style_info_label
lv_style_init(&style_info_label);
lv_style_set_bg_opa(&style_info_label, LV_OPA_TRANSP);//LV_OPA_TRANSP  LV_OPA_10
lv_style_set_bg_color(&style_info_label, lv_color_hex(0x000000));
lv_style_set_radius(&style_info_label, 30);
lv_style_set_pad_hor(&style_info_label, 14);
lv_style_set_pad_ver(&style_info_label, 6);
lv_style_set_text_color(&style_info_label, lv_color_hex(0xffffff));
lv_style_set_text_font(&style_info_label, &lv_font_montserrat_20);




// TIME
label_Time = lv_label_create(lv_screen_active());
lv_obj_add_style(label_Time, &style_UHR, 0);
//lv_obj_set_style_text_font(label_Time, &DSEG7ModernBold, LV_PART_MAIN);
lv_obj_set_pos(label_Time, 5, 5);
lv_obj_set_size(label_Time, 790, 220);    
//aktuele_zeit = rtc.now();

while(getLocalTime(&aktuele_zeit, 5000)==0) {
      delay(100);
    }

sprintf(buff,"%02d:%02d",aktuele_zeit.tm_hour,aktuele_zeit.tm_min);
lv_label_set_text(label_Time, buff);



label_info = lv_label_create(lv_screen_active());
lv_obj_add_style(label_info, &style_info_label, 0);
lv_obj_set_pos(label_info, 5, 440);
lv_obj_set_size(label_info, 790, 35);


sprintf(buff,"%.2s %i.%.3s.%04d %02d:%02d",
                                                            &wochenTage[aktuele_zeit.tm_wday][0],
                                                            aktuele_zeit.tm_mday,
                                                            &monateKurz[aktuele_zeit.tm_mon][0],
                                                            aktuele_zeit.tm_year + 1900,
                                                            aktuele_zeit.tm_hour,
                                                            aktuele_zeit.tm_min);

lv_label_set_text(label_info, buff);

lv_unlock();




  for (;;) 
  {
    getLocalTime(&aktuele_zeit, 5000);
    if(sekunde_old!=aktuele_zeit.tm_sec)
    {
      sekunde_old=aktuele_zeit.tm_sec;
      sensor_sht3x.begin(Wire, SHT30_I2C_ADDR_44); // ggf. SHT31 / SHT35 oder ADDR_45 anpassen
      if (sensor_sht3x.measureSingleShot(REPEATABILITY_LOW, false, t, h) == 0) {
        t=t -2.3;
        h=h +3.5;

    }
      
      // UBaseType_t minFree = uxTaskGetStackHighWaterMark(nullptr);
      // uint32_t peakUsed = net_wetter_task_StackDepth - minFree;
      // Serial.printf("uhr_task: %lu / %lu Bytes (min. frei: %u Bytes)\n",
      //             (unsigned long)peakUsed,
      //             (unsigned long)uhr_task_StackDepth,
      //             (unsigned int)minFree);
    }

    if(minute_old!=aktuele_zeit.tm_min)
    {
      minute_old=aktuele_zeit.tm_min;
      
      sprintf(buff,"%.2s %i.%.3s.%4d %02d:%02d:%02d    %0.1f°C %0.1f%%Rh ",
                                                            &wochenTage[aktuele_zeit.tm_wday][0],
                                                            aktuele_zeit.tm_mday,
                                                            &monateKurz[aktuele_zeit.tm_mon][0],
                                                            aktuele_zeit.tm_year + 1900,
                                                            aktuele_zeit.tm_hour,
                                                            aktuele_zeit.tm_min,
                                                            aktuele_zeit.tm_sec,
                                                            t,
                                                            h);
      lv_lock();
      lv_label_set_text(label_info, buff);
      //lv_unlock();

      //TIME
      sprintf(buff,"%02d:%02d",aktuele_zeit.tm_hour,aktuele_zeit.tm_min);
      //lv_lock();
      lv_label_set_text(label_Time, buff);
      lv_unlock();
    }
    
    //uxTaskGetStackHighWaterMark(NULL);
    
    
    vTaskDelay(pdMS_TO_TICKS(100));


  
  }
}


void load_uhrtask(void)
{
  xTaskCreatePinnedToCore(
      uhr_task,
      "uhr_task",
      uhr_task_StackDepth,
      nullptr,
      1,
      nullptr,
      1 // Core 0; leave Core 1 free for Arduino loop() if needed
  );
  
}