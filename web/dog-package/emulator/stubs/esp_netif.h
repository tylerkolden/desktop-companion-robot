#pragma once
struct esp_netif_t;
enum { ESP_NETIF_OP_SET, ESP_NETIF_CAPTIVEPORTAL_URI };
inline esp_netif_t *esp_netif_get_handle_from_ifkey(const char*) { return nullptr; }
inline void esp_netif_dhcps_stop(esp_netif_t*) {} inline void esp_netif_dhcps_start(esp_netif_t*) {}
inline void esp_netif_dhcps_option(esp_netif_t*,int,int,void*,int) {}
