#pragma once

#include "http.h"

#include "user_interface.h"

using connectstatus = station_status_t;

enum modes : uint8_t {
    CLIENT = STATION_MODE,
    ROUTER = SOFTAP_MODE,
    ROUTERxCLIENT = STATIONAP_MODE
};

enum ifmodes : uint8_t {
    CLIENT_IF = STATION_IF,
    ROUTER_IF = SOFTAP_IF
};

struct WiFicfg {
    union {
        station_config clientcfg;
        softap_config  routercfg;
        scan_config      scancfg;
    };
};

WiFicfg WiFicfgrouter(const char* WiFi_name,const char* WiFi_password,AUTH_MODE authmode,
    uint8 channel = 6,uint8 ssid_hidden = 0,uint8 max_connection = 4,uint16 beacon_interval = 100);

WiFicfg WiFicfgclient(const char* WiFi_name,const char* WiFi_password);

WiFicfg WiFicfgscan(uint8_t* ssid = NULL,uint8_t* bssid = NULL,uint8_t channel = 0,uint8_t showhidden = 1);

void WiFimode(modes mode);

void WiFiset(modes mode,WiFicfg& cfg);

inline void WiFiconnect() {
    wifi_station_connect();
}

inline void WiFidisconnect() {
    wifi_station_disconnect();
}

inline void WiFiautoconnect(uint8_t num) {
    wifi_station_set_auto_connect(num);
}

inline connectstatus WiFistatus() {
    return wifi_station_get_connect_status();
}

inline void WiFidisable() {
    wifi_set_opmode(NULL_MODE);
}

extern void (*scanfunc)(bss_info*);

void ICACHE_FLASH_ATTR scandone(void* arg,STATUS status);

inline void WiFiscan(WiFicfg* cfg,void (*func)(bss_info*)) {
    scanfunc = func;
    wifi_station_scan(&cfg->scancfg,scandone);
}

inline ip_info WiFiip(ifmodes mode) {
    ip_info ip;
    wifi_get_ip_info(mode,&ip);
    return ip;
}