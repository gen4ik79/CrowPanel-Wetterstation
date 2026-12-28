#ifndef ISO8601_H
#define ISO8601_H

#include <Arduino.h>

#include <string>
#include <RTClib.h>
#include <time.h>

int getIsoWeekdayFromString(const char* isoDate);
int getIsoMonthFromString(const char* isoDate);
int getIsoDayFromString(const char* isoDate);
int getIsoTimeFromString(const char* isoDate,char* time);


#endif