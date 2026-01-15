#include "NetDrv.h"

enum NetDrv_Wifi_Status_en NetDrv_Wifi_Status = WIFI_DISCONNECTED;
esp_event_loop_handle_t NetDrv_Wifi_EventHdl = NULL;

void NetDrv_Init(void)
{
    NetDrv_Wifi_Status = WIFI_DISCONNECTED;
    NetDrv_Wifi_EventHdl = NULL;

    esp_err_t cfg_error = 0;

    /* initialize LwIP stack */
    cfg_error = esp_netif_init();
    ESP_ERROR_CHECK(cfg_error);

    /* create event handler  */
    esp_event_loop_args_t loop_args = {
        .queue_size = CONFIG_ESP_SYSTEM_EVENT_QUEUE_SIZE,
        .task_name = "wifi_evt",
        .task_stack_size = ESP_TASKD_EVENT_STACK,
        .task_priority = ESP_TASKD_EVENT_PRIO,
        .task_core_id = 0};

    cfg_error = esp_event_loop_create(&loop_args, &NetDrv_Wifi_EventHdl);
    ESP_ERROR_CHECK(cfg_error);

    /* create a default network interface instance */
    esp_netif_create_default_wifi_sta();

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
            .threshold = 0}};
    cfg_error = esp_wifi_set_config(WIFI_IF_STA, &wifi_cfg);
    ESP_ERROR_CHECK(cfg_error);

    /* start WIFI */
    cfg_error = esp_wifi_start();
    ESP_ERROR_CHECK(cfg_error);
}
