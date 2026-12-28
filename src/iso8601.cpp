
#include "iso8601.h"




int getIsoWeekdayFromString(const char* isoDate) {
  int year, month, day;
  if(isoDate==nullptr) return 1;
  if (sscanf(isoDate, "%4d-%2d-%2d", &year, &month, &day) != 3) {
    return 1;
  }

  struct tm tm = {0};
  tm.tm_year  = year - 1900;
  tm.tm_mon   = month - 1;
  tm.tm_mday  = day;
  tm.tm_hour  = 12; // Mittag vermeidet Sprünge bei DST-Wechsel
  tm.tm_isdst = -1;

  if (mktime(&tm) == -1) {
    return 1;
  }

  
  return tm.tm_wday;
}

int getIsoMonthFromString(const char* isoDate) {
  int year, month, day;
  if(isoDate==nullptr) return 1;
  if (sscanf(isoDate, "%4d-%2d-%2d", &year, &month, &day) != 3) {
    return 1;
  }
  return month ;
}
int getIsoDayFromString(const char* isoDate) {
  int year, month, day;
  if(isoDate==nullptr) return 1;
  if (sscanf(isoDate, "%4d-%2d-%2d", &year, &month, &day) != 3) {
    return 1;
  }
  return day ;
}

//1234567890123456
//2026-12-26T23:30
int getIsoTimeFromString(const char* isoDate,char* time) {
  int stunde, minute;
  char std[3];
  char min[3];
  if(isoDate==nullptr) 
  {
    sprintf(time,"nullptr");
    return -1;
  }
  
  std[0]=isoDate[12];
  std[1]=isoDate[11];
  std[2]=0;
  min[0]=isoDate[15];
  min[1]=isoDate[14];
  min[2]=0;
  // if (sscanf(isoDate, "T%2d:%2d", &stunde, &minute) != 3) {
  //   return -1;
  // }
  
  sprintf(time,"%s:%s",std,min);
  return 0;


}