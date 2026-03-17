#ifndef NetDrv
#define NetDrv

#include "defines.h"

#define MAX_AP_RECORDS 20

enum NetDrv_WifiStatus_en
{
    WIFI_DISCONNECTED = 0,
    WIFI_CONNECTED
};

void NetDrv_Init();
void NetDrv_Operate();
void NetDrv_GetConnectionState();
void NetDrv_Connect();

#endif