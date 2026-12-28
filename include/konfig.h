#ifndef KONFIG_H
#define KONFIG_H


//#define wetter_minuten_delay 5
// #define STR_MODULE "CC1101"
// //#define RF_CC1101
// //#define RF_MODULE_RECEIVER_GPIO 8
// #define RF_MODULE_CS 19
// #define RF_MODULE_SCK 5
// #define RF_MODULE_MISO 4
// #define RF_MODULE_MOSI 6
// #define RF_MODULE_GDO0  8    // CC1101 GDO0 (RX data/interrupt) -> ESP32 GPIO 16
// #define RF_MODULE_GDO2 -1

// #ifndef RF_MODULE_FREQUENCY
// #define RF_MODULE_FREQUENCY 433.92
// #endif


// #define JSON_MSG_BUFFER 512

// #define background_color 0x6

//const char* ntpServer = "de.pool.ntp.org";
//const char* timeZone = "CET-1CEST,M3.5.0,M10.5.0/3";

//const char* serverPath = "http://api.open-meteo.com/v1/forecast?latitude=52.02&longitude=8.53&timezone=Europe%2FBerlin&timeformat=iso8601&current=temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code&hourly=temperature_2m,relative_humidity_2m,wind_speed_10mm,weather_code";

//http://api.open-meteo.com/v1/forecast?latitude=52.02&longitude=8.53&daily=temperature_2m,relative_humidity_2m,wind_speed_10mm
/*
https://api.open-meteo.com/v1/forecast?latitude=52.02&longitude=8.53&daily=weather_code
https://api.open-meteo.com/v1/forecast?latitude=52.02&longitude=8.53&hourly=weather_code

http://api.open-meteo.com/v1/forecast?latitude=52.02&longitude=8.53&timezone=Europe%2FBerlin&timeformat=iso8601&current=temperature_2m,relative_humidity_2m,wind_speed_10m,weather_code&hourly=temperature_2m,relative_humidity_2m,wind_speed_10mm,weather_code

timeformat=unixtime

*/
#endif