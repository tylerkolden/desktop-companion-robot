#pragma once
#include <Arduino.h>
// Flash memory. It lives outside the program's own variables, so it survives a restart.
struct Preferences {
  struct Item { char k[12]; int v; };
  static Item items[64]; static int count;
  bool begin(const char*,bool) { return true; } void end() {}
  int getInt(const char *k,int d) { for(int i=0;i<count;i++) if(!strcmp(items[i].k,k)) return items[i].v; return d; }
  void putInt(const char *k,int v) {
    emu::spend(500);
    for(int i=0;i<count;i++) if(!strcmp(items[i].k,k)) { items[i].v=v; return; }
    if(count<64) { strncpy(items[count].k,k,11); items[count++].v=v; }
  }
  bool getBool(const char *k,bool d) { return getInt(k,d); } void putBool(const char *k,bool v) { putInt(k,v); }
};
