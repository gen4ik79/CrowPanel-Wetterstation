#ifndef WMO_CODE_H
#define WMO_CODE_H



int wetter_icon_wmocode(int wmo_code);




#endif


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


0: { code: 0, de: 'Klarer Himmel', en: 'Clear sky', iconDay: 'clear-day', iconNight: 'clear-night' },
1: { code: 1, de: 'Überwiegend klar', en: 'Mainly clear', iconDay: 'mostly-clear-day', iconNight: 'mostly-clear-night' },
2: { code: 2, de: 'Teilweise bewölkt', en: 'Partly cloudy', iconDay: 'partly-cloudy-day', iconNight: 'partly-cloudy-night' },
3: { code: 3, de: 'Bedeckt', en: 'Overcast', iconDay: 'overcast', iconNight: 'overcast' },

45: { code: 45, de: 'Nebel', en: 'Fog', iconDay: 'fog', iconNight: 'fog' },
48: { code: 48, de: 'Raureifnebel', en: 'Depositing rime fog', iconDay: 'rime-fog', iconNight: 'rime-fog' },

51: { code: 51, de: 'Leichter Nieselregen', en: 'Light drizzle', iconDay: 'drizzle', iconNight: 'drizzle' },
53: { code: 53, de: 'Mäßiger Nieselregen', en: 'Moderate drizzle', iconDay: 'drizzle', iconNight: 'drizzle' },
55: { code: 55, de: 'Starker Nieselregen', en: 'Dense drizzle', iconDay: 'drizzle', iconNight: 'drizzle' },
56: { code: 56, de: 'Leichter gefrierender Nieselregen', en: 'Light freezing drizzle', iconDay: 'freezing-drizzle', iconNight: 'freezing-drizzle' },
57: { code: 57, de: 'Starker gefrierender Nieselregen', en: 'Dense freezing drizzle', iconDay: 'freezing-drizzle', iconNight: 'freezing-drizzle' },

61: { code: 61, de: 'Leichter Regen', en: 'Slight rain', iconDay: 'rain-light', iconNight: 'rain-light' },
63: { code: 63, de: 'Mäßiger Regen', en: 'Moderate rain', iconDay: 'rain', iconNight: 'rain' },
65: { code: 65, de: 'Starker Regen', en: 'Heavy rain', iconDay: 'rain-heavy', iconNight: 'rain-heavy' },
66: { code: 66, de: 'Leichter gefrierender Regen', en: 'Light freezing rain', iconDay: 'freezing-rain', iconNight: 'freezing-rain' },
67: { code: 67, de: 'Starker gefrierender Regen', en: 'Heavy freezing rain', iconDay: 'freezing-rain', iconNight: 'freezing-rain' },

71: { code: 71, de: 'Leichter Schneefall', en: 'Slight snow fall', iconDay: 'snow-light', iconNight: 'snow-light' },
73: { code: 73, de: 'Mäßiger Schneefall', en: 'Moderate snow fall', iconDay: 'snow', iconNight: 'snow' },
75: { code: 75, de: 'Starker Schneefall', en: 'Heavy snow fall', iconDay: 'snow-heavy', iconNight: 'snow-heavy' },
77: { code: 77, de: 'Schneegriesel', en: 'Snow grains', iconDay: 'snow-grains', iconNight: 'snow-grains' },

80: { code: 80, de: 'Leichter Regenschauer', en: 'Slight rain showers', iconDay: 'shower-rain-day', iconNight: 'shower-rain-night' },
81: { code: 81, de: 'Mäßiger Regenschauer', en: 'Moderate rain showers', iconDay: 'shower-rain-day', iconNight: 'shower-rain-night' },
82: { code: 82, de: 'Heftiger Regenschauer', en: 'Violent rain showers', iconDay: 'rain-heavy', iconNight: 'rain-heavy' },
85: { code: 85, de: 'Leichter Schneeschauer', en: 'Slight snow showers', iconDay: 'shower-snow-day', iconNight: 'shower-snow-night' },
86: { code: 86, de: 'Starker Schneeschauer', en: 'Heavy snow showers', iconDay: 'shower-snow-day', iconNight: 'shower-snow-night' },

95: { code: 95, de: 'Gewitter', en: 'Thunderstorm', iconDay: 'thunderstorm', iconNight: 'thunderstorm' },
96: { code: 96, de: 'Gewitter mit leichtem Hagel', en: 'Thunderstorm with slight hail', iconDay: 'thunderstorm-hail', iconNight: 'thunderstorm-hail' },
99: { code: 99, de: 'Gewitter mit starkem Hagel', en: 'Thunderstorm with heavy hail', iconDay: 'thunderstorm-hail', iconNight: 'thunderstorm-hail' },

*/