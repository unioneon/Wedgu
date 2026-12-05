#pragma once
#include <string>
#include "z8_widget_icons.h"
namespace weathericons {
// Internal condition IDs follow AccuWeather. WMO IDs are translated by ParseOpenMeteo.
// Approved Z8 export (2026-12-03): full 26x26 viewport, 1.5px rounded strokes.
inline const char* Id(int code) {
 switch(code) {
 case 1:case 2:return "weather_sun";
 case 3:case 4:return "weather_partial_day";
 case 5:case 37:return "weather_haze";
 case 6:case 7:case 8:return "weather_cloud";
 case 11:return "weather_fog";
 case 12:case 13:case 14:return "weather_rain_heavy";
 case 15:case 16:case 17:case 41:case 42:return "weather_thunder";
 case 18:case 39:case 40:return "weather_rain";
 case 19:case 20:case 21:case 22:case 23:return "weather_snow";
 case 24:case 25:case 26:case 29:return "weather_sleet";
 case 30:return "weather_heat";
 case 31:return "weather_frost";
 case 32:return "weather_wind";
 case 33:case 34:return "weather_moon";
 case 35:case 36:case 38:return "weather_partial_night";
 case 43:case 44:return "weather_night_snow";
 default:return "unknown";
 }
}
inline std::string Paths(int code){return z8icons::Path(Id(code));}
}
