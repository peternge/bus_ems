#ifndef TASKMGR
#define TASKMGR

#include "defines.h"

#define STACKDEPTH_2MS      256

void TaskMgr_Init(void);
task TaskMgr_1s(void * pvParameters);

#endif