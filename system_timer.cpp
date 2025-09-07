/*==============================================================================

   VXe^C}[ [system_timer.h]
                                                         Author : Youhei Sato
                                                         Date   : 2018/06/17
--------------------------------------------------------------------------------

==============================================================================*/
#include <Windows.h>


/*------------------------------------------------------------------------------
   O[o
------------------------------------------------------------------------------*/
static bool g_bTimerStopped = true; // XgbvtO
static LONGLONG g_TicksPerSec = 0;  // Pbv
static LONGLONG g_StopTime;         // Xgbv
static LONGLONG g_LastElapsedTime;  // L^XV
static LONGLONG g_BaseTime;         // {


/*------------------------------------------------------------------------------
   vg^Cv
------------------------------------------------------------------------------*/
// ~~A
static LARGE_INTEGER GetAdjustedCurrentTime(void);


/*------------------------------------------------------------------------------
   `
------------------------------------------------------------------------------*/

// VXe^C}[
void SystemTimer_Initialize(void)
{
    g_bTimerStopped = true;
    g_TicksPerSec = 0;
    g_StopTime = 0;
    g_LastElapsedTime = 0;
    g_BaseTime = 0;

    // \ptH[}XJE^g
    LARGE_INTEGER ticksPerSec = { 0 };
    QueryPerformanceFrequency(&ticksPerSec);
    g_TicksPerSec = ticksPerSec.QuadPart;
}

// VXe^C}[Zbg
void SystemTimer_Reset(void)
{
    LARGE_INTEGER time = GetAdjustedCurrentTime();

    g_BaseTime = g_LastElapsedTime = time.QuadPart;
    g_StopTime = 0;
    g_bTimerStopped = false;
}

// VXe^C}[X^[g
void SystemTimer_Start(void)
{
    // 
    LARGE_INTEGER time = { 0 };
    QueryPerformanceCounter(&time);

    // vXgbv
    if( g_bTimerStopped ) {
        // ~{XV
        g_BaseTime += time.QuadPart - g_StopTime;
    }

    g_StopTime = 0;
    g_LastElapsedTime = time.QuadPart;
    g_bTimerStopped = false;
}

// VXe^C}[Xgbv
void SystemTimer_Stop(void)
{
    if( g_bTimerStopped ) return;

    LARGE_INTEGER time = { 0 };
    QueryPerformanceCounter(&time);

    g_LastElapsedTime = g_StopTime = time.QuadPart; // ~L^
    g_bTimerStopped = true;
}

// VXe^C}[0.1bi
void SystemTimer_Advance(void)
{
    g_StopTime += g_TicksPerSec / 10;
}

// v
double SystemTimer_GetTime(void)
{
    LARGE_INTEGER time = GetAdjustedCurrentTime();

    return (double)(time.QuadPart - g_BaseTime) / (double)g_TicksPerSec;
}

// 
double SystemTimer_GetAbsoluteTime(void)
{
    LARGE_INTEGER time = { 0 };
    QueryPerformanceCounter(&time);

    return time.QuadPart / (double)g_TicksPerSec;
}

// o
double SystemTimer_GetElapsedTime(void)
{
    LARGE_INTEGER time = GetAdjustedCurrentTime();

    double elapsed_time = (double)(time.QuadPart - g_LastElapsedTime) / (double)g_TicksPerSec;
    g_LastElapsedTime = time.QuadPart;

    // ^C}[mAXVONvB
    // elapsed_timeAvZbTd[hA`vZbTVbtAO\B
    // ACXbhSetThreadAffinityMaskoAvZbTVbtKvB
    // [J[XbhSetThreadAffinityMaskoACXbhW^C}[f[^LRs[gpB
    if( elapsed_time < 0.0 ) {
        elapsed_time = 0.0;
    }

    return elapsed_time;
}

// VXe^C}[~H
bool SystemTimer_IsStoped(void)
{
    return g_bTimerStopped;
}

// Xbh1vZbTiXbhj
void LimitThreadAffinityToCurrentProc(void)
{
    HANDLE hCurrentProcess = GetCurrentProcess();

    // Get the processor affinity mask for this process
    DWORD_PTR dwProcessAffinityMask = 0;
    DWORD_PTR dwSystemAffinityMask = 0;

    if( GetProcessAffinityMask(hCurrentProcess, &dwProcessAffinityMask, &dwSystemAffinityMask) != 0 && dwProcessAffinityMask ) {
        // Find the lowest processor that our process is allows to run against
        DWORD_PTR dwAffinityMask = (dwProcessAffinityMask & ((~dwProcessAffinityMask) + 1));

        // Set this as the processor that our thread must always run against
        // This must be a subset of the process affinity mask
        HANDLE hCurrentThread = GetCurrentThread();
        if( INVALID_HANDLE_VALUE != hCurrentThread ) {
            SetThreadAffinityMask(hCurrentThread, dwAffinityMask);
            CloseHandle(hCurrentThread);
        }
    }

    CloseHandle(hCurrentProcess);
}

// ~~A
LARGE_INTEGER GetAdjustedCurrentTime(void)
{
    LARGE_INTEGER time;
    if( g_StopTime != 0 ) {
        time.QuadPart = g_StopTime;
    }
    else {
        QueryPerformanceCounter(&time);
    }

    return time;
}
