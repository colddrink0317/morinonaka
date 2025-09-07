/*==============================================================================

   VXe^C}[ [system_timer.h]
                                                         Author : Youhei Sato
                                                         Date   : 2018/06/17
--------------------------------------------------------------------------------

==============================================================================*/
#ifndef SYSTEM_TIMER_H_
#define SYSTEM_TIMER_H_


/*------------------------------------------------------------------------------
   vg^Cv
------------------------------------------------------------------------------*/

// VXe^C}[
void SystemTimer_Initialize(void);

// VXe^C}[Zbg
void SystemTimer_Reset(void);

// VXe^C}[X^[g
void SystemTimer_Start(void);

// VXe^C}[Xgbv
void SystemTimer_Stop(void);

// VXe^C}[0.1bi
void SystemTimer_Advance(void);

// v
double SystemTimer_GetTime(void);

// 
double SystemTimer_GetAbsoluteTime(void);

// o
double SystemTimer_GetElapsedTime(void);

// VXe^C}[~H
bool SystemTimer_IsStoped(void);

// Xbh1vZbTiXbhj
void LimitThreadAffinityToCurrentProc(void);

#endif // SYSTEM_TIMER_H_
