
#include "app_wetter.h"


extern QueueHandle_t wetter_Queue;
//extern struct wetter_data weterdaten[5];
char wetter_server[512];



void jsontoTm(struct tm * zeit, JSONVar daten)
{
    struct tm tmm = {0};
    //0123456789012345
    //2027-01-02T12:00
    const char* buf = (const char*)daten;
    char buf_jahr[5]={0};
    char buf_monat[3]={0};
    char buf_tag[3]={0};
    
    char buf_stunde[3]={0};
    char buf_min[3]={0};

    strlcpy(buf_jahr,&buf[0],5);
    strlcpy(buf_monat,&buf[5],3);
    strlcpy(buf_tag,&buf[8],3);

    strlcpy(buf_stunde,&buf[11],3);

    strlcpy(buf_min,&buf[14],3);
    
    
    // Serial.print(buf_jahr);
    // Serial.print(" ");
    // Serial.print(buf_monat);
    // Serial.print(" ");
    // Serial.print(buf_tag);
    // Serial.print(" ");
    // Serial.print(buf_stunde);
    // Serial.print(" ");
    // Serial.print(buf_min);
    // Serial.println(" ");

    //String zzz = JSON.stringify(daten); // wetter_daten_json["current"]["time"];


    tmm.tm_year= atoi(buf_jahr)-1900;//.substring(1,5).toInt()-1900;
    tmm.tm_mon= atoi(buf_monat)-1;// zzz.substring(6,8).toInt()-1;
    tmm.tm_mday= atoi(buf_tag);//zzz.substring(9,11).toInt();
    tmm.tm_hour= atoi(buf_stunde);//zzz.substring(12,14).toInt();
    tmm.tm_min= atoi(buf_min);//zzz.substring(15,17).toInt();
    tmm.tm_sec=0;
    tmm.tm_isdst = -1; 
    time_t ts = mktime(&tmm);
    //Serial.println(zzz);
    //strptime(zzz.c_str() , "%Y-%m-%dT%H:%M", zeit);
    memcpy(zeit ,&tmm,sizeof(tmm));

    //strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tmm);
    //Serial.println(buf);
    
}
void get_wetter(void)
{
    HTTPClient http;
    int httpResponseCode;
    struct wetter_data wetter_daten_Queue[5]={0};
    struct tm time_array[254]={0};
    int time_array_len=0;
    int wetter_icon_array[254];
    int wetter_icon_array_len=0;

    double temperatur_array[254];
    int temperatur_array_len=0;

    double humidity_array[254];
    int humidity_array_len=0;

    JSONVar arr_json;

    if (WiFi.status() != WL_CONNECTED) return;
    http.setReuse(0);
    http.begin( wetter_server);//, test_root_ca);
    httpResponseCode = http.GET();
    if (httpResponseCode == 0) 
    {
        
        http.end();
        return ;
    }
    JSONVar wetter_daten_json = JSON.parse(http.getString());
    if (JSON.typeof(wetter_daten_json) == "undefined") 
    {
        http.end();
        return ;
    }


    if(JSON.typeof(wetter_daten_json["current"]["weather_code"]) != "undefined")
        wetter_daten_Queue[0].wetter_code= (int) wetter_daten_json["current"]["weather_code"];
    //else wetter_daten_Queue[0].wetter_code= (int) 120;

    if(JSON.typeof(wetter_daten_json["current"]["temperature_2m"]) != "undefined") 
        wetter_daten_Queue[0].temperatur=(double) wetter_daten_json["current"]["temperature_2m"];
    //else wetter_daten_Queue[0].temperatur=(double) 0.0;


    if(JSON.typeof(wetter_daten_json["current"]["relative_humidity_2m"]) != "undefined") 
        wetter_daten_Queue[0].humidity =(double) wetter_daten_json["current"]["relative_humidity_2m"];
    //else  wetter_daten_Queue[0].humidity =(double)0.0;
            
    if(JSON.typeof(wetter_daten_json["current"]["time"]) != "undefined") 
    {
        struct tm tmm = {0};
        jsontoTm(&tmm,wetter_daten_json["current"]["time"]);
        memcpy(&wetter_daten_Queue[0], &tmm, sizeof(tmm));
    }
    arr_json=JSONVar();
    arr_json = wetter_daten_json["hourly"]["time"];
    if (JSON.typeof(arr_json) == "array") 
    {
        time_array_len= arr_json.length();
        for (int i = 0; i < arr_json.length(); i++) 
        {
            if (JSON.typeof(arr_json[i]) != "undefined") 
            {
                jsontoTm(&time_array[i],arr_json[i]);
            }
        
        }  
    }

    arr_json=JSONVar();
    arr_json = wetter_daten_json["hourly"]["temperature_2m"];
    if (JSON.typeof(arr_json) == "array") 
    {
        temperatur_array_len=arr_json.length();
        for (int i = 0; i < arr_json.length(); i++) 
        {
            if (JSON.typeof(arr_json[i]) != "undefined") temperatur_array[i]=(double)arr_json[i];
        }  
    }

    arr_json=JSONVar();
    arr_json = wetter_daten_json["hourly"]["relative_humidity_2m"];
    if (JSON.typeof(arr_json) == "array") 
    {
        humidity_array_len=arr_json.length();
        for (int i = 0; i < arr_json.length(); i++) 
        {
            if (JSON.typeof(arr_json[i]) != "undefined") humidity_array[i]=((double)arr_json[i]);
        }  
    }

    arr_json=JSONVar();
    arr_json = wetter_daten_json["hourly"]["weather_code"];
    if (JSON.typeof(arr_json) == "array") 
    {
        wetter_icon_array_len=arr_json.length();
        for (int i = 0; i < arr_json.length(); i++) 
        {
            if (JSON.typeof(arr_json[i]) != "undefined") wetter_icon_array[i]=((int)arr_json[i]);
        }  
    }

    int start_data=0;
    struct tm start_time={0};
    start_time.tm_hour= wetter_daten_Queue[0].zeit.tm_hour;
    start_time.tm_mday= wetter_daten_Queue[0].zeit.tm_mday;

    for (int i =0 ;i<time_array_len;i++) {
        if(time_array[i].tm_hour==wetter_daten_Queue[0].zeit.tm_hour && time_array[i].tm_mday==wetter_daten_Queue[0].zeit.tm_mday && time_array[i].tm_mon==wetter_daten_Queue[0].zeit.tm_mon) break;
        start_data++;
    }

    int a_wettercode=wetter_daten_Queue[0].wetter_code;//wettercode[start_data];
    
    int symbol_platz=1;

    for(int i = start_data + 1;i<wetter_icon_array_len;i++)
    {
        if(a_wettercode!=wetter_icon_array[i] )//|| a_temp!=temperatur[i] || a_humi!= humidity[i])
        {
            wetter_daten_Queue[symbol_platz].wetter_code=wetter_icon_array[i];
            wetter_daten_Queue[symbol_platz].temperatur = temperatur_array[i];
            wetter_daten_Queue[symbol_platz].humidity = humidity_array[i];
            memcpy(&wetter_daten_Queue[symbol_platz].zeit, &time_array[i], sizeof(time_array[i]));
            a_wettercode=wetter_icon_array[i];
            symbol_platz++;
            if(symbol_platz==5) break;
        }
    }
    xQueueSend(wetter_Queue, &wetter_daten_Queue[0], portMAX_DELAY);



}

void net_wetter_task(void *param)
{
  (void)param;
  
  struct tm aktuele_zeit{0};
  struct tm old_zeit={0};
  uint8_t old_sec=0xFF;

  for (;;) 
  {
    
    get_wetter();
    vTaskDelay(pdMS_TO_TICKS(1000UL*60UL*15UL));
    
  }
}

void load_wetter_task(char * server)
{
    memcpy(wetter_server, server, 512);
    xTaskCreatePinnedToCore(
      net_wetter_task,
      "net_wetter_task",
      net_wetter_task_StackDepth,
      nullptr,
      2,
      nullptr,
      1 // Core 0; leave Core 1 free for Arduino loop() if needed
  );
  
}

//uxTaskGetStackHighWaterMark(NULL);
      //



      // if(aktuele_zeit.tm_sec!=old_sec)
    // {
    //   UBaseType_t minFree = uxTaskGetStackHighWaterMark(nullptr);
    //   uint32_t peakUsed = net_wetter_task_StackDepth - minFree;
    //   Serial.printf("net_wetter_task: %lu / %lu Bytes (min. frei: %u Bytes)\n",
    //               (unsigned long)peakUsed,
    //               (unsigned long)net_wetter_task_StackDepth,
    //               (unsigned int)minFree);
    //   old_sec=aktuele_zeit.tm_sec;
    // }