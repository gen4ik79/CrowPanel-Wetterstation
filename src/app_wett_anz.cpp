
#include "app_wett_anz.h"

extern "C" {
LV_IMAGE_DECLARE(WMO00);
LV_IMAGE_DECLARE(WMO01);
LV_IMAGE_DECLARE(WMO02);
LV_IMAGE_DECLARE(WMO03);
LV_IMAGE_DECLARE(WMO45);
LV_IMAGE_DECLARE(WMO48);
LV_IMAGE_DECLARE(WMO51);
LV_IMAGE_DECLARE(WMO53);
LV_IMAGE_DECLARE(WMO55);
LV_IMAGE_DECLARE(WMO56);
LV_IMAGE_DECLARE(WMO57);
LV_IMAGE_DECLARE(WMO61);
LV_IMAGE_DECLARE(WMO63);
LV_IMAGE_DECLARE(WMO65);
LV_IMAGE_DECLARE(WMO66);
LV_IMAGE_DECLARE(WMO67);
LV_IMAGE_DECLARE(WMO71);
LV_IMAGE_DECLARE(WMO73);
LV_IMAGE_DECLARE(WMO75);
LV_IMAGE_DECLARE(WMO77);
LV_IMAGE_DECLARE(WMO80);
LV_IMAGE_DECLARE(WMO81);
LV_IMAGE_DECLARE(WMO82);
LV_IMAGE_DECLARE(WMO85);
LV_IMAGE_DECLARE(WMO86);
LV_IMAGE_DECLARE(WMO95);
LV_IMAGE_DECLARE(WMO96);
LV_IMAGE_DECLARE(WMO99);
LV_IMAGE_DECLARE(WMONOIMAGE);
}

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
                                                  &WMONOIMAGE};//28




extern QueueHandle_t wetter_Queue;

const String weekDays[] ={"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
const String monateKurz[] = {
  "Jan", "Feb", "Mär", "Apr",
  "Mai", "Jun", "Jul", "Aug",
  "Sep", "Okt", "Nov", "Dez"
};
                      
int wetter_icon_wmocode(int wmo_code)
{
  int ret=0xFFFF;
  switch (wmo_code)
  {
  case 0:// • 0 / 1 / 2 / 3. Klarer Himmel (0), überwiegend klar (1), teilweise bewölkt (2), bedeckt (3).
  case 1:
  case 2:
  case 3:
    ret=wmo_code;
    break;
  case 45:// • 45 / 48. Nebel (45) und Nebel mit Reifablagerung (48).
    ret=4;
    break;
  case 48:
    ret=5;
    break;

  case 51:// • 51 / 53 / 55. Leichter, mäßiger und dichter Sprühregen.
    ret=6;
    break;
  case 53:
    ret=7;
    break;
  case 55:
    ret=8;
    break;
  case 56:
    ret=9;
    break;
  case 57:
    ret=10;
    break;


  case 61:// • 61 / 63 / 65. Leichter, mäßiger und starker Regen.
    ret=11;
    break;
  case 63:
    ret=12;
    break;
  case 65:
    ret=13;
    break;
  case 66:
    ret=14;
    break;
  case 67:
    ret=15;
    break;
  


  case 71:// • 71 / 73 / 75. Leichter, mäßiger und starker Schneefall.
    ret=16;
    break;
  case 73:
    ret=17;
    break;
  case 75:
    ret=18;
    break;
  case 77:
    ret=19;
    break;




  case 80://// • 80 / 81 / 82. Leichte, mäßige und heftige Regenschauer.
    ret=20;
    break;
  case 81:
    ret=21;
    break;
  case 82:
    ret=22;
    break;
  case 85:
    ret=23;
    break;
  case 86:
    ret=24;
    break;


  case 95:// • 95 / 96 / 99. Gewitter (95) sowie Gewitter mit leichtem oder starkem Hagel (96, 99).
    ret=25;
    break;
  case 96:
    ret=26;
    break;
  case 99:
    ret=27;
    break;
  default:
    ret = 28;
    break;
  }
  return ret;
}


static void wetter_anzeige_task(void *param)
{
  (void)param;
  char buff[256];

  static lv_style_t style_wetter_label;
  static lv_style_t style_wetter_img;

  struct wetter_data wetter_daten_Queue[5]={0};

  lv_obj_t *label_Wetter_Jetz= nullptr;
  lv_obj_t *label_Wetter_1= nullptr;
  lv_obj_t *label_Wetter_2= nullptr;
  lv_obj_t *label_Wetter_3= nullptr;
  lv_obj_t *label_Wetter_4= nullptr;
  

  lv_obj_t * img_wetter_jetzt ;//= lv_image_create(lv_screen_active());
  lv_obj_t * img_wetter_1 ;
  lv_obj_t * img_wetter_2 ;
  lv_obj_t * img_wetter_3 ;
  lv_obj_t * img_wetter_4 ;

lv_lock();
    // Styles style_wetter_label
lv_style_init(&style_wetter_label);
lv_style_set_bg_opa(&style_wetter_label, LV_OPA_TRANSP);//LV_OPA_TRANSP  LV_OPA_10
lv_style_set_bg_color(&style_wetter_label, lv_color_hex(0x000000));
lv_style_set_radius(&style_wetter_label, 30);
lv_style_set_pad_hor(&style_wetter_label, 14);
lv_style_set_pad_ver(&style_wetter_label, 6);
lv_style_set_text_color(&style_wetter_label, lv_color_hex(0xffffff));
lv_style_set_text_font(&style_wetter_label, &lv_font_montserrat_20);
lv_style_set_text_align(&style_wetter_label, LV_TEXT_ALIGN_CENTER);

// Styles style_wetter_img
lv_style_init(&style_wetter_img);
lv_style_set_bg_opa(&style_wetter_img, LV_OPA_TRANSP);//LV_OPA_TRANSP  LV_OPA_10
lv_style_set_bg_color(&style_wetter_img, lv_color_hex(0x000000));
lv_style_set_radius(&style_wetter_img, 10);
lv_style_set_pad_hor(&style_wetter_img, 14);
lv_style_set_pad_ver(&style_wetter_img, 6);
lv_style_set_text_color(&style_wetter_img, lv_color_hex(0xffffff));
lv_style_set_text_font(&style_wetter_img, &lv_font_montserrat_20);


// Wetter

// IMAGES
img_wetter_jetzt = lv_image_create(lv_screen_active());
lv_obj_add_style(img_wetter_jetzt, &style_wetter_img, 0);
lv_obj_set_pos(img_wetter_jetzt, 16, 325);
lv_obj_set_size(img_wetter_jetzt, 128, 100);
//lv_image_set_src(img_wetter_jetzt, wetter_icons[wetter_icon_wmocode(120)]);

img_wetter_1 = lv_image_create(lv_screen_active());
lv_obj_add_style(img_wetter_1, &style_wetter_img, 0);
lv_obj_set_pos(img_wetter_1, 176, 325);
lv_obj_set_size(img_wetter_1, 128, 100);
//lv_image_set_src(img_wetter_1, wetter_icons[wetter_icon_wmocode(120)]);

img_wetter_2 = lv_image_create(lv_screen_active());
lv_obj_add_style(img_wetter_2, &style_wetter_img, 0);
lv_obj_set_pos(img_wetter_2, 336, 325);
lv_obj_set_size(img_wetter_2, 128, 100);
//lv_image_set_src(img_wetter_2, wetter_icons[wetter_icon_wmocode(120)]);

img_wetter_3 = lv_image_create(lv_screen_active());
lv_obj_add_style(img_wetter_3, &style_wetter_img, 0);
lv_obj_set_pos(img_wetter_3, 496, 325);
lv_obj_set_size(img_wetter_3, 128, 100);
//lv_image_set_src(img_wetter_3, wetter_icons[wetter_icon_wmocode(120)]);

img_wetter_4 = lv_image_create(lv_screen_active());
lv_obj_add_style(img_wetter_4, &style_wetter_img, 0);
lv_obj_set_pos(img_wetter_4, 656, 325);
lv_obj_set_size(img_wetter_4, 128, 100);
//lv_image_set_src(img_wetter_4, wetter_icons[wetter_icon_wmocode(120)]);



// LABELS
label_Wetter_Jetz = lv_label_create(lv_screen_active());
lv_obj_add_style(label_Wetter_Jetz, &style_wetter_label, 0);
lv_obj_set_pos(label_Wetter_Jetz, 0, 230);
lv_obj_set_size(label_Wetter_Jetz, 160, 205);
//lv_label_set_text(label_Wetter_Jetz, "No Data\nNo Data\nNo Data");



label_Wetter_1 = lv_label_create(lv_screen_active());
lv_obj_add_style(label_Wetter_1, &style_wetter_label, 0);
lv_obj_set_pos(label_Wetter_1, 160, 230);
lv_obj_set_size(label_Wetter_1, 160, 205);
//lv_label_set_text(label_Wetter_1, "No Data\nNo Data\nNo Data");



label_Wetter_2 = lv_label_create(lv_screen_active());
lv_obj_add_style(label_Wetter_2, &style_wetter_label, 0);
lv_obj_set_pos(label_Wetter_2, 320, 230);
lv_obj_set_size(label_Wetter_2, 160, 205);
//lv_label_set_text(label_Wetter_2, "No Data\nNo Data\nNo Data");



label_Wetter_3 = lv_label_create(lv_screen_active());
lv_obj_add_style(label_Wetter_3, &style_wetter_label, 0);
lv_obj_set_pos(label_Wetter_3, 480, 230);
lv_obj_set_size(label_Wetter_3, 160, 205);
//lv_label_set_text(label_Wetter_3, "No Data\nNo Data\nNo Data");



label_Wetter_4 = lv_label_create(lv_screen_active());
lv_obj_add_style(label_Wetter_4, &style_wetter_label, 0);
lv_obj_set_pos(label_Wetter_4, 640, 230);
lv_obj_set_size(label_Wetter_4, 160, 205);
//lv_label_set_text(label_Wetter_4, "No Data\nNo Data\nNo Data");


lv_unlock();

//0x400556d5

for (;;) 
  {
    if (wetter_Queue != nullptr && xQueueReceive(wetter_Queue, &wetter_daten_Queue, 0) == pdTRUE) 
    {
      sprintf(buff,"%s %i.%s\n%02d:%02d\n%0.1f°C\n%0.1f%%rh",weekDays[wetter_daten_Queue[0].zeit.tm_wday].c_str(),
                                                          wetter_daten_Queue[0].zeit.tm_mday,
                                                          monateKurz[wetter_daten_Queue[0].zeit.tm_mon].c_str(),
                                                          wetter_daten_Queue[0].zeit.tm_hour,
                                                          wetter_daten_Queue[0].zeit.tm_min,
                                                          wetter_daten_Queue[0].temperatur,
                                                          wetter_daten_Queue[0].humidity);
      
      lv_lock();
      lv_label_set_text(label_Wetter_Jetz, buff);
      lv_image_set_src(img_wetter_jetzt, wetter_icons[wetter_icon_wmocode(wetter_daten_Queue[0].wetter_code)]);


      sprintf(buff,"%s %i.%s\n%02d:%02d\n%0.1f°C\n%0.1f%%rh",weekDays[wetter_daten_Queue[1].zeit.tm_wday].c_str(),
                                                          wetter_daten_Queue[1].zeit.tm_mday,
                                                          monateKurz[wetter_daten_Queue[1].zeit.tm_mon].c_str(),
                                                          wetter_daten_Queue[1].zeit.tm_hour,
                                                          wetter_daten_Queue[1].zeit.tm_min,
                                                          wetter_daten_Queue[1].temperatur,
                                                          wetter_daten_Queue[1].humidity);
      lv_label_set_text(label_Wetter_1, buff);
      lv_image_set_src(img_wetter_1,  wetter_icons[wetter_icon_wmocode(wetter_daten_Queue[1].wetter_code)]);

      sprintf(buff,"%s %i.%s\n%02d:%02d\n%0.1f°C\n%0.1f%%rh",weekDays[wetter_daten_Queue[2].zeit.tm_wday].c_str(),
                                                          wetter_daten_Queue[2].zeit.tm_mday,
                                                          monateKurz[wetter_daten_Queue[2].zeit.tm_mon].c_str(),
                                                          wetter_daten_Queue[2].zeit.tm_hour,
                                                          wetter_daten_Queue[2].zeit.tm_min,
                                                          wetter_daten_Queue[2].temperatur,
                                                          wetter_daten_Queue[2].humidity);
      lv_label_set_text(label_Wetter_2, buff);
      lv_image_set_src(img_wetter_2,  wetter_icons[wetter_icon_wmocode(wetter_daten_Queue[2].wetter_code)]);

      sprintf(buff,"%s %i.%s\n%02d:%02d\n%0.1f°C\n%0.1f%%rh",weekDays[wetter_daten_Queue[3].zeit.tm_wday].c_str(),
                                                          wetter_daten_Queue[3].zeit.tm_mday,
                                                          monateKurz[wetter_daten_Queue[3].zeit.tm_mon].c_str(),
                                                          wetter_daten_Queue[3].zeit.tm_hour,
                                                          wetter_daten_Queue[3].zeit.tm_min,
                                                          wetter_daten_Queue[3].temperatur,
                                                          wetter_daten_Queue[3].humidity);
      lv_label_set_text(label_Wetter_3, buff);
      lv_image_set_src(img_wetter_3,  wetter_icons[wetter_icon_wmocode(wetter_daten_Queue[3].wetter_code)]);

      sprintf(buff,"%s %i.%s\n%02d:%02d\n%0.1f°C\n%0.1f%%rh",weekDays[wetter_daten_Queue[4].zeit.tm_wday].c_str(),
                                                          wetter_daten_Queue[4].zeit.tm_mday,
                                                          monateKurz[wetter_daten_Queue[4].zeit.tm_mon].c_str(),
                                                          wetter_daten_Queue[4].zeit.tm_hour,
                                                          wetter_daten_Queue[4].zeit.tm_min,
                                                          wetter_daten_Queue[4].temperatur,
                                                          wetter_daten_Queue[4].humidity);
      lv_label_set_text(label_Wetter_4, buff);
      lv_image_set_src(img_wetter_4,  wetter_icons[wetter_icon_wmocode(wetter_daten_Queue[4].wetter_code)]);


      lv_unlock();
                                                          
    }

    vTaskDelay(pdMS_TO_TICKS(100));

  }


}

void load_wetteranzeigetask(void)
{
  xTaskCreatePinnedToCore(
      wetter_anzeige_task,
      "wetteranzeige",
      wettanz_task_StackDepth,
      nullptr,
      1,
      nullptr,
      1 // Core 0; leave Core 1 free for Arduino loop() if needed
  );
  
}

















         // //Wetter Jetzt
      // if (wetter_Queue != nullptr && xQueueReceive(wetter_Queue, &received, 0) == pdTRUE) 
      // {
        
      //   //Serial.printf("(%u Bytes) %s\n", static_cast<unsigned>(received.len), received.data);
      //   getIsoTimeFromString(received.time_curr.c_str(),tim_iso);
      //   sprintf(buff,"%s %i.%s \n%s\n%0.1f°C\n%0.1f%%rh\n%i",
      //                                                       weekDays[getIsoWeekdayFromString(received.time_curr.c_str())].c_str(),
      //                                                       getIsoDayFromString(received.time_curr.c_str()),
      //                                                       monateKurz[getIsoMonthFromString(received.time_curr.c_str())].c_str(),
      //                                                       tim_iso,
      //                                                       received.temperature_curr,
      //                                                       received.humidity_curr,
      //                                                       received.wetter_code_curr);
      //   lv_label_set_text(label_Wetter_Jetz, buff);
      //   lv_image_set_src(img_wetter_jetzt, wetter_icons[wetter_icon_wmocode(received.wetter_code_curr)]);
        
      //   //Serial.printf("Freier Heap: %lu Bytes\n", ESP.getFreeHeap());
      //   getIsoTimeFromString(received.time[0].c_str(),tim_iso);
      //   sprintf(buff,"%s %i.%s \n%s\n%0.1f°C\n%0.1f%%rh\n%i",
      //                                                       weekDays[getIsoWeekdayFromString(received.time[0].c_str())].c_str(),
      //                                                       getIsoDayFromString(received.time[0].c_str()),
      //                                                       monateKurz[getIsoMonthFromString(received.time[0].c_str())].c_str(),
      //                                                       tim_iso,
      //                                                       received.temperature[0],
      //                                                       received.humidity[0],
      //                                                       received.wetter_code[0]);

      //   //sprintf(buff,"%s\n%0.1f°C\n%0.1f%%rh\n%i",received.time[0].substring(11,19).c_str(),received.temperature[0],received.humidity[0],received.wetter_code[0]);
      //   lv_label_set_text(label_Wetter_1, buff);
      //   lv_image_set_src(img_wetter_1, wetter_icons[wetter_icon_wmocode(received.wetter_code[0])]);
      //   //Serial.printf("Freier Heap: %lu Bytes\n", ESP.getFreeHeap());

      //   getIsoTimeFromString(received.time[1].c_str(),tim_iso);
      //   sprintf(buff,"%s %i.%s \n%s\n%0.1f°C\n%0.1f%%rh\n%i",
      //                                                       weekDays[getIsoWeekdayFromString(received.time[1].c_str())].c_str(),
      //                                                       getIsoDayFromString(received.time[1].c_str()),
      //                                                       monateKurz[getIsoMonthFromString(received.time[1].c_str())].c_str(),
      //                                                       tim_iso,
      //                                                       received.temperature[1],
      //                                                       received.humidity[1],
      //                                                       received.wetter_code[1]);

      //   //sprintf(buff,"%s\n%0.1f°C\n%0.1f%%rh\n%i",received.time[1].substring(11,19).c_str(),received.temperature[1],received.humidity[1],received.wetter_code[1]);
      //   lv_label_set_text(label_Wetter_2, buff);
      //   lv_image_set_src(img_wetter_2, wetter_icons[wetter_icon_wmocode(received.wetter_code[1])]);
      //   //Serial.printf("Freier Heap: %lu Bytes\n", ESP.getFreeHeap());

      //   getIsoTimeFromString(received.time[2].c_str(),tim_iso);
      //   sprintf(buff,"%s %i.%s \n%s\n%0.1f°C\n%0.1f%%rh\n%i",
      //                                                       weekDays[getIsoWeekdayFromString(received.time[2].c_str())].c_str(),
      //                                                       getIsoDayFromString(received.time[2].c_str()),
      //                                                       monateKurz[getIsoMonthFromString(received.time[2].c_str())].c_str(),
      //                                                       tim_iso,
      //                                                       received.temperature[2],
      //                                                       received.humidity[2],
      //                                                       received.wetter_code[2]);
      //   //sprintf(buff,"%s\n%0.1f°C\n%0.1f%%rh\n%i",received.time[2].substring(11,19).c_str(),received.temperature[2],received.humidity[2],received.wetter_code[2]);
      //   lv_label_set_text(label_Wetter_3, buff);
      //   lv_image_set_src(img_wetter_3, wetter_icons[wetter_icon_wmocode(received.wetter_code[2])]);
      //   //Serial.printf("Freier Heap: %lu Bytes\n", ESP.getFreeHeap());

      //   getIsoTimeFromString(received.time[3].c_str(),tim_iso);
      //   sprintf(buff,"%s %i.%s \n%s\n%0.1f°C\n%0.1f%%rh\n%i",
      //                                                       weekDays[getIsoWeekdayFromString(received.time[3].c_str())].c_str(),
      //                                                       getIsoDayFromString(received.time[3].c_str()),
      //                                                       monateKurz[getIsoMonthFromString(received.time[3].c_str())].c_str(),
      //                                                       tim_iso,
      //                                                       received.temperature[3],
      //                                                       received.humidity[3],
      //                                                       received.wetter_code[3]);
      //   //sprintf(buff,"%s\n%0.1f°C\n%0.1f%%rh\n%i",received.time[3].substring(11,19).c_str(),received.temperature[3],received.humidity[3],received.wetter_code[3]);
      //   lv_label_set_text(label_Wetter_4, buff);
      //   lv_image_set_src(img_wetter_4, wetter_icons[wetter_icon_wmocode(received.wetter_code[3])]);

      // }