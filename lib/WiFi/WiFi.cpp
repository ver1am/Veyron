#include "WiFi.h"

extern "C" {
    #include "c_types.h"           // uint8, uint32
    #include "osapi.h"             // os_memcpy, os_memset, os_sprintf
    #include "user_interface.h"    // WiFi режим + подключение (неизбежно)
    #include "lwip/tcp.h"          // TCP raw API (тянет ip_addr.h, err.h)
}

WiFicfg WiFicfgrouter(const char* WiFi_name,const char* WiFi_password,AUTH_MODE authmode,
                        uint8 channel,uint8 ssid_hidden,uint8 max_connection,uint16 beacon_interval) 
{
    WiFicfg config;
    os_memset(&config, 0, sizeof(config));

    uint8_t WiFi_name_len = strlen(WiFi_name);
    os_memcpy(config.routercfg.ssid, WiFi_name, WiFi_name_len);
    config.routercfg.ssid_len = WiFi_name_len;

    uint8_t WiFi_password_len = strlen(WiFi_password);
    if (WiFi_password_len < 8) return config; // TODO Поломается все

    os_memcpy(config.routercfg.password, WiFi_password, WiFi_password_len);

    config.routercfg.authmode = authmode;
    config.routercfg.channel = channel;
    config.routercfg.ssid_hidden = ssid_hidden;
    config.routercfg.max_connection = max_connection;
    config.routercfg.beacon_interval = beacon_interval;

    return config;
}

WiFicfg WiFicfgclient(const char* WiFi_name,const char* WiFi_password) 
{
    WiFicfg config;
    os_memset(&config, 0, sizeof(config));

    os_strcpy((char*)config.clientcfg.ssid, WiFi_name);
    os_strcpy((char*)config.clientcfg.password, WiFi_password);

    return config;
}

WiFicfg WiFicfgscan(uint8_t* ssid,uint8_t* bssid,uint8_t channel,uint8_t showhidden) 
{
    WiFicfg config;
    os_memset(&config, 0, sizeof(config));

    config.scancfg.ssid = ssid;
    config.scancfg.bssid = bssid;
    config.scancfg.channel = channel;
    config.scancfg.show_hidden = showhidden;
    // scantype / scantime

    return config;
}

void WiFimode(modes mode) 
{
    wifi_set_opmode(mode);
}

void WiFiset(modes mode,WiFicfg& cfg) 
{
    WiFimode(mode);

    if (mode == ROUTER) {
        wifi_softap_set_config(&cfg.routercfg);
    } else if (mode == CLIENT) {
        wifi_station_set_config(&cfg.clientcfg);
    }
}

void (*scanfunc)(bss_info*);

void ICACHE_FLASH_ATTR scandone(void* arg,STATUS status) 
{
    if (status != OK) return;

    bss_info* bss = (bss_info*)arg;

    scanfunc(bss);
}