#include "http.h"

static struct {
    const char* path;
    void (*page)(tcp_pcb*,char*);
} route[MAX_ROUTES] = {};

// TODO
uint8_t base = 0; // Send user on this site if link dont exist

void ICACHE_FLASH_ATTR http_send(tcp_pcb* pcb, const char* data) 
{
    char header[128];
    os_sprintf(header,
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html; charset=" HTTP_CHARSET "\r\n"
    "Content-Length: %d\r\n"
    "Connection: close\r\n\r\n",
    strlen(data));

    tcp_write(pcb,header,strlen(header),TCP_WRITE_FLAG_COPY);
    tcp_write(pcb,data,strlen(data),TCP_WRITE_FLAG_COPY);

    tcp_output(pcb);
}

err_t ICACHE_FLASH_ATTR http_recv(void* arg, tcp_pcb* pcb, 
                                  pbuf* p, err_t err) 
{
    if (p == NULL) {
        tcp_close(pcb);
        return ERR_OK;
    }

    char req[256];
    uint16_t len = p->len < 255 ? p->len : 255; // Защита от переполнения
    os_memcpy(req, p->payload, len);
    req[len] = '\0';

    bool d = false;

    for (uint8_t i = 0;i < MAX_ROUTES;i++) {
        if (route[i].path == 0) continue;

        char pattern[20] = {}; // TODO
        os_sprintf(pattern,"GET %s ",route[i].path);
        if (strstr(req,pattern)) {
            route[i].page(pcb,req);
            d = true;
            break;
        }
    }

    if (d == false) route[base].page(pcb,req);

    tcp_recved(pcb, p->tot_len); 
    pbuf_free(p);
    tcp_close(pcb);

    return ERR_OK;
}

err_t ICACHE_FLASH_ATTR http_accept(void *arg, struct tcp_pcb *newpcb, err_t err) 
{
    tcp_recv(newpcb, http_recv);

    return ERR_OK;
}

void http_route(const char* path,void (*func)(tcp_pcb*,char*),bool base) 
{
    for (uint8_t i = 0; i < MAX_ROUTES; i++) {
        if (route[i].path == nullptr) {
            route[i].path = path;
            route[i].page = func;
            base = i;
            break;
        }
    }
}

void http_begin(uint16_t port)
{
    tcp_pcb* pcb = tcp_new();

    tcp_bind(pcb, IP_ADDR_ANY, port);

    pcb = tcp_listen(pcb);

    tcp_accept(pcb, http_accept);
}