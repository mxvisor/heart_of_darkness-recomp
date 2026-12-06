/*
 *  Heart of Darkness Win32 import shim - generated from the import table of HODWIN32.EXE
 *  by SR-SDK/tools/gen_import_shim.py. Generated: 2026-12-02
 */

#if !defined(_WINAPI_GAME_H_INCLUDED_)
#define _WINAPI_GAME_H_INCLUDED_

#include "platform.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint32_t CCALL LoadLibraryExA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL GetUserDefaultLangID_c(void);
uint32_t CCALL GetSystemInfo_c(uint32_t a0);
uint32_t CCALL WaitForSingleObject_c(uint32_t a0, uint32_t a1);
uint32_t CCALL ResumeThread_c(uint32_t a0);
uint32_t CCALL CreateThread_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL CreateEventA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL SuspendThread_c(uint32_t a0);
uint32_t CCALL SetEvent_c(uint32_t a0);
uint32_t CCALL FreeLibrary_c(uint32_t a0);
uint32_t CCALL ExitThread_c(uint32_t a0);
uint32_t CCALL ResetEvent_c(uint32_t a0);
uint32_t CCALL WaitForMultipleObjects_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL TerminateProcess_c(uint32_t a0, uint32_t a1);
uint32_t CCALL GetTickCount_c(void);
uint32_t CCALL RtlUnwind_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL GetCurrentThreadId_c(void);
uint32_t CCALL TlsSetValue_c(uint32_t a0, uint32_t a1);
uint32_t CCALL TlsAlloc_c(void);
uint32_t CCALL SetLastError_c(uint32_t a0);
uint32_t CCALL TlsGetValue_c(uint32_t a0);
uint32_t CCALL InterlockedDecrement_c(uint32_t a0);
uint32_t CCALL InterlockedIncrement_c(uint32_t a0);
uint32_t CCALL LCMapStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL LCMapStringW_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL MsgWaitForMultipleObjects_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL SendMessageA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL FindWindowA_c(uint32_t a0, uint32_t a1);
uint32_t CCALL RegisterClassExA_c(uint32_t a0);
uint32_t CCALL LoadStringA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);
uint32_t CCALL RegQueryValueExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL RegOpenKeyExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
uint32_t CCALL RegCloseKey_c(uint32_t a0);
uint32_t CCALL RegSetValueExA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
uint32_t CCALL joyGetPosEx_c(uint32_t a0, uint32_t a1);
uint32_t CCALL joyGetDevCapsA_c(uint32_t a0, uint32_t a1, uint32_t a2);
uint32_t CCALL DirectInputCreateA_c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3);

#ifdef __cplusplus
}
#endif

#endif
