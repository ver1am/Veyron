#pragma once

#define HTTP_CHARSET "utf-8"

#define MAX_ROUTES 10

#include "c_types.h"
#include "lwip/tcp.h"

// base : Send user on this site if link dont exist
void http_route(const char* path,void (*func)(tcp_pcb*,char*),bool base = false);

// http_send for answers
void http_begin(uint16_t port);

void ICACHE_FLASH_ATTR http_send(tcp_pcb* pcb, const char* data);