#pragma once
#include <Arduino.h>
// The dog's web server. The page hands it one request; the program answers it inside loop(), as on the dog.
struct WebServer {
  typedef void (*Fn)();
  struct Route { const char *path; Fn fn; } routes[16]; int count=0; Fn missing=nullptr;
  char path[64]={0}; struct Arg { char k[16], v[64]; } args[8]; int nargs=0; bool waiting=false;
  int code=0; char type[48]={0}; uint8_t body[65536]; size_t len=0;
  WebServer(int) {}
  void on(const char *p,Fn f) { routes[count++]={p,f}; } void onNotFound(Fn f) { missing=f; } void begin() {}
  bool hasArg(const char *k) { for(int i=0;i<nargs;i++) if(!strcmp(args[i].k,k)) return true; return false; }
  String arg(const char *k) { for(int i=0;i<nargs;i++) if(!strcmp(args[i].k,k)) return String(args[i].v); return String(); }
  void sendHeader(const char*,const char*) {}
  void send(int c,const char *t,const char *b) { put(c,t,b,strlen(b)); }
  void send_P(int c,const char *t,PGM_P b) { put(c,t,b,strlen(b)); }
  void send_P(int c,const char *t,PGM_P b,size_t n) { put(c,t,b,n); }
  void put(int c,const char *t,const void *b,size_t n) {
    code=c; strncpy(type,t,sizeof type-1); len=n<sizeof body ? n : sizeof body; memcpy(body,b,len); emu::spend(3000);
  }
  static int hex(char c) { return c<='9' ? c-'0' : (c|32)-'a'+10; }
  static void decode(char *d,size_t cap,const char *s,const char *e) {
    size_t n=0; while(s<e && n+1<cap) { if(*s=='%' && e-s>2) { d[n++]=char(hex(s[1])*16+hex(s[2])); s+=3; } else { d[n++]=*s=='+' ? ' ' : *s; s++; } } d[n]=0;
  }
  void request(const char *u) {
    const char *q=strchr(u,'?'), *end=u+strlen(u); decode(path,sizeof path,u,q ? q : end); nargs=0;
    while(q && nargs<8) {
      const char *k=q+1, *e=strchr(k,'&'); const char *stop=e ? e : end; const char *eq=(const char*)memchr(k,'=',stop-k);
      decode(args[nargs].k,16,k,eq ? eq : stop); decode(args[nargs].v,64,eq ? eq+1 : stop,stop); nargs++; q=e;
    }
    waiting=true; code=0;
  }
  void handleClient() {
    if(!waiting) return;
    waiting=false; emu::spend(2000);
    for(int i=0;i<count;i++) if(!strcmp(routes[i].path,path)) { routes[i].fn(); return; }
    if(missing) missing();
  }
};
