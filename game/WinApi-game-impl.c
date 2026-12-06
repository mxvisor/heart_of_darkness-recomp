/*
 *  Heart of Darkness: the values the game's installer writes into the registry
 *  (HKLM\SOFTWARE\Amazing Studio\Heart Of Darkness).
 *
 *  HODWin32.exe reads PAF_PATH there to find the PAF archive it streams the
 *  cinematics and the sound from; the installer points it at <CD>\paf.  The
 *  port's game directory holds the disc as well (PAF/HOD.PAF), so the path is
 *  the PAF directory under the data root.  VERSION is the installed version's
 *  string (the installer writes it too).
 */

#include "Game_hooks.h"
#include "Game_vfs.h"
#include "WinApi-config.h"
#include "WinApi-registry.h"

#include <stdint.h>
#include <stdio.h>
#include "Game_memory.h"

#define HOD_REGISTRY_KEY "HKLM\\SOFTWARE\\Amazing Studio\\Heart Of Darkness"

static void Game_RegistryInit(void)
{
    const char *root = Game_DataRoot();
    char paf_path[1024];

    if (root == NULL) return;
    snprintf(paf_path, sizeof(paf_path), "%s\\PAF", root);
    Winapi_RegistrySetString(HOD_REGISTRY_KEY, "PAF_PATH", paf_path);
    Winapi_RegistrySetString(HOD_REGISTRY_KEY, "VERSION", "1.4");
}

void Game_WinStart(void)
{
    Game_RegistryInit();
}

/*
 * The shading of a rectangle of the screen (loc_4348F4).  The game writes the
 * loop as x86 code at run time (loc_434820: a block of 12 bytes as many times
 * as the widest rectangle, and a tail) and calls into it, so that it runs
 * width blocks a row:
 *
 *   block:  mov dx, [ebx+esi*2]   ; a 16-bit index of a second buffer
 *           mov ah, [edx]         ; edx: a 64 KiB table, its low half the index
 *           lodsb                 ; the pixel
 *           mov al, [eax]         ; eax: a 64 KiB table, indexed by ah:al
 *           mov [esi-1], al
 *   tail:   add esi, pitch - width
 *           add ebx, edi
 *           dec ecx
 *           jnz first block
 *           ret
 *
 * The recompiled program cannot run code made at run time: this is that code,
 * called with its registers; the width and the step of a row are where the
 * game put them (the entry at [0x451A10], the tail at [0x451A14] with the
 * step at +2).  Returns the guest's esi at the end.
 */
#define GEN_ENTRY 0x451A10u     /* the first block that runs */
#define GEN_TAIL 0x451A14u      /* the tail, after the last block */

#ifdef __cplusplus
extern "C"
#endif
uint32_t Game_ShadeRows(uint32_t esi, uint32_t ebx, uint32_t edx, uint32_t eax, uint32_t ecx, uint32_t edi)
{
    const uint32_t entry = *(const uint32_t *)GAME_GUEST32_TO_PTR(GEN_ENTRY);
    const uint32_t tail = *(const uint32_t *)GAME_GUEST32_TO_PTR(GEN_TAIL);
    const uint32_t width = (tail - entry) / 12;
    const uint32_t step = *(const uint32_t *)GAME_GUEST32_TO_PTR(tail + 2);
    const uint32_t index_table = edx & 0xffff0000u, shade_table = eax & 0xffff0000u;

    do
    {
        uint32_t i;

        for (i = 0; i < width; i++)
        {
            uint16_t index = *(const uint16_t *)GAME_GUEST32_TO_PTR(ebx + esi * 2);
            uint8_t level = *(const uint8_t *)GAME_GUEST32_TO_PTR(index_table | index);
            uint8_t *pixel = (uint8_t *)GAME_GUEST32_TO_PTR(esi);

            *pixel = *(const uint8_t *)GAME_GUEST32_TO_PTR(shade_table | ((uint32_t)level << 8) | *pixel);
            esi++;
        }
        esi += step;
        ebx += edi;
    } while (--ecx != 0);
    return esi;
}
