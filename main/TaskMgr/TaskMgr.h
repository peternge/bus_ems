#ifndef TASKMGR
#define TASKMGR

#include "defines.h"

#define STACKDEPTH_2MS      256

void TaskMgr_Init(void);
task TaskMgr_Main(void * pvParameters);
task TaskMgr_Network(void * pvParameters);

#endif