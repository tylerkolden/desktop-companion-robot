#pragma once
#include <Arduino.h>
enum { WIFI_AP=2 };
struct WiFiClass { void mode(int) {} bool softAP(const char*,const char*,int,int,int) { return true; } uint32_t softAPIP() { return 0; } };
extern WiFiClass WiFi;
