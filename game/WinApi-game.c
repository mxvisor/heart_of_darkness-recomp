/*
 *  Heart of Darkness Win32 import shim - link-correct stubs.
 *
 *  Every import resolves and every wrapper pops the right number of stdcall
 *  arguments, so the port links. Replace a stub by the real function.
 *
 *  Generated: 2026-12-02
 */

#include "WinApi-game.h"
#include "Game_memory.h"

#ifdef __cplusplus
extern "C" {
#endif

/* LoadLibraryExA (KERNEL32.dll): the game asks for HOD_LG09.dll and HOD_Res.dll,
 * which this release does not have; it does without them */
uint32_t CCALL LoadLibraryExA_c(uint32_t a0, uint32_t a1, uint32_t a2)
{
    (void)a0; (void)a1; (void)a2;
    return 0;
}

#ifdef __cplusplus
}
#endif
