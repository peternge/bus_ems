#include "NetDrv.h"

enum NetDrv_WifiStatus_en NetDrv_WifiStatus = WIFI_DISCONNECTED;
esp_netif_t * NetDrv_NetworkInterface = NULL;


void NetDrv_Init(void)
{
    NetDrv_WifiStatus = WIFI_DISCONNECTED;

    esp_err_t cfg_error = 0;

    /* initialize LwIP stack */
    cfg_error = esp_netif_init();
    ESP_ERROR_CHECK(cfg_error);

    /* create a default network interface instance */
    NetDrv_NetworkInterface = esp_netif_create_default_wifi_sta();

    /* create wifi event loop */
    cfg_error = esp_event_loop_create_default();
    
    /* create a default initialization config */
    wifi_init_config_t wifi_init_cfg = WIFI_INIT_CONFIG_DEFAULT();
    cfg_error = esp_wifi_init(&wifi_init_cfg);
    ESP_ERROR_CHECK(cfg_error);

    /* configure WIFI */
    cfg_error = esp_wifi_set_mode(WIFI_MODE_STA);
    ESP_ERROR_CHECK(cfg_error);

    wifi_config_t wifi_cfg = {
        .sta = {
            .ssid = PARAM_WIFI_SSID_STR,
            .password = PARAM_WIFI_PASS_STR,
            .scan_method = WIFI_FAST_SCAN,
            .bssid_set = 0,
            .channel = 0,
            .sort_method = WIFI_CONNECT_AP_BY_SIGNAL,
            .threshold = {
                .rssi= 0,
                .authmode = WIFI_AUTH_WPA2_PSK
            } 
        }
    };
    cfg_error = esp_wifi_set_config(WIFI_IF_STA, &wifi_cfg);
    ESP_ERROR_CHECK(cfg_error);

    /* start WIFI */
    cfg_error = esp_wifi_start();
    ESP_ERROR_CHECK(cfg_error);
}

void NetDrv_Operate(void)
{
    NetDrv_GetConnectionState();
    if (NetDrv_WifiStatus == WIFI_DISCONNECTED)
    {
        NetDrv_Connect();
    }
}

void NetDrv_GetConnectionState(void)
{
    wifi_ap_record_t ap_info;
    esp_netif_ip_info_t ip_info;
    u8 connection_state = 0;
    /* check physical connection */
    if (esp_wifi_sta_get_ap_info(&ap_info) == ESP_OK)
    {
        ESP_LOGI("NetDrv", "WiFi physical layer connected.");
        connection_state = 1;
    }
    else
    {
        ESP_LOGI("NetDrv", "WiFi physical layer not connected.");
    }

    if (connection_state == 0)
    {
        return;
    }

    /* check for IP address state*/
    if (esp_netif_is_netif_up(NetDrv_NetworkInterface)) 
    {
        esp_netif_get_ip_info(NetDrv_NetworkInterface, &ip_info);
        if (ip_info.ip.addr != 0) {
            ESP_LOGI("NetDrv", "IP address: " IPSTR, IP2STR(&ip_info.ip));
            connection_state = 1;
        }
        else
        {
            ESP_LOGI("NetDrv", "WiFi ip address not established.");
        }
    }

    switch (connection_state)
    {
        case 0:
            NetDrv_WifiStatus = WIFI_DISCONNECTED;
            break;
        case 1:
            NetDrv_WifiStatus = WIFI_CONNECTED;
            break;
        default:
            NetDrv_WifiStatus = WIFI_DISCONNECTED;
            break;
    }
}

void NetDrv_Connect(void)
{
    esp_err_t connect_error = 0;
    connect_error = esp_wifi_connect();
    ESP_ERROR_CHECK_WITHOUT_ABORT(connect_error);
}