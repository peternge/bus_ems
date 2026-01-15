#ifndef RelDrv
#define RelDrv

#include "defines.h"

enum RelDrv_State_en {
    RELDRV_BAT = 0,
    RELDRV_EXT,
    RELDRV_FAILSAFE,
    RELDRV_INIT
};

enum RelDrv_BatState_en
{
    BATSTATE_OFF = 0,
    BATSTATE_LOW,
    BATSTATE_ON
};

enum RelDrv_ExternalState_en
{
    EXTSTATE_OFF = 0,
    EXTSTATE_ON
};

enum RelDrv_InverterSupplyState_en
{
    INVSPLYSTATE_OFF = 0,
    INVSPLYSTATE_ON
};

enum RelDrv_RelaisState_en
{
    RELSTATE_OFF = 0,
    RELSTATE_ON
};

struct RelDrv_BatteryState_st {
    enum RelDrv_BatState_en RelDrv_BatState_0;
    enum RelDrv_BatState_en RelDrv_BatState_1;
    enum RelDrv_BatState_en RelDrv_BatState_2;
};

void RelDrv_Init(void);
void RelDrv_Operate(void);
void RelDrv_IdentifyAndSetSwitchRequest(void);
void RelDrv_PlausibilityCheck(void);
u8 RelDrv_CheckPlausibilityFor_BatteryState(u8);
u8 RelDrv_CheckPlausibilityFor_ExternalState(u8);
void RelDrv_ResetCounters(void);
void RelDrv_PerformSwitchRequest(void);
void RelDrv_InterpretMeasurements(void);
void RelDrv_UpdateBatteryState(enum RelDrv_BatState_en *, float *);

void RelDrv_ReportAllStates(void);
void RelDrv_ReportBatteryState(u8, enum RelDrv_BatState_en *);
void RelDrv_ReportRelDrvState(void);
void RelDrv_ReportExternalState(void);
void RelDrv_ReportInvSplyState(void);
void RelDrv_ReportRelaisState(void);

#endif