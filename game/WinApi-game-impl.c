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
#include "Game_osd.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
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

/*
 * The black borders around the picture (the frame crop mod).
 *
 * The game draws at 512x384 but asks DirectDraw for 640x480: in its display
 * init (loc_436FA0) the picture origin in the frame is computed as
 * ((height-384)/2)*pitch + (width-512)/2 (loc_437289, stored at [0x476B30])
 * and every screen draws at that origin, leaving 64 pixels of black at the
 * sides and 48 at the top and bottom.  The two pushes of 640/480 before the
 * call of loc_436FA0 (loc_433DD2/loc_433DCD, instruction_replacements.sci)
 * are replaced by calls of Game_DisplayWidth/Game_DisplayHeight below: with
 * the mod on the game asks for the 512x384 mode its picture already has, its
 * own computation makes the origin (0,0) and there is no border in the
 * surface itself, except the shake: the game adds a random shake offset to
 * the origin each frame (the margins absorb it in the original), which the
 * blit below applies as a geometric shift with the mod on (the strips it
 * uncovers stay black).  The mode is asked once,
 * at the start, so the panel's item (and Frame_Crop of the settings file, and
 * $HOD_FRAME_CROP over both) takes effect from the next start.
 */
static int game_frame_crop = 0;    /* the mod: 512x384 instead of 640x480; off by default, as in the original */
static int game_frame_crop_active = 0; /* the mode the display was actually asked for: takes effect from the next start */

static int Game_FrameCropOn(void)
{
    const char *e = getenv(GAME_ENV("FRAME_CROP"));

    if (e != NULL) return (strcasecmp(e, "off") != 0) && (strcmp(e, "0") != 0);
    return game_frame_crop;
}

#ifdef __cplusplus
extern "C"
#endif
uint32_t Game_DisplayWidth(void)
{
    game_frame_crop_active = Game_FrameCropOn();
    return game_frame_crop_active ? 512 : 640;
}

#ifdef __cplusplus
extern "C"
#endif
uint32_t Game_DisplayHeight(void)
{
    game_frame_crop_active = Game_FrameCropOn();
    return game_frame_crop_active ? 384 : 480;
}

/*
 * The shake components: at the imul of loc_40D3D9 the game holds the shake
 * x offset in esi and the y offset in eax, then folds them into the linear
 * origin [0x476B30] -- from the sum alone the components cannot be recovered
 * when their signs differ.  Game_DoubleBlit below needs them separately to
 * clip the shifted picture geometrically (the linear stream of the original
 * wraps a shifted row's tail into the next row, which the 640x480 margins
 * hide but a full-surface picture does not).
 */
static int32_t game_shake_x = 0;
static int32_t game_shake_y = 0;

#ifdef __cplusplus
extern "C"
#endif
uint32_t Game_SetShake(uint32_t x, uint32_t y)
{
    game_shake_x = (int32_t)x;
    game_shake_y = (int32_t)y;
    return y;
}

/*
 * The doubling blit of the 256x192 picture into the locked surface
 * (loc_437870, called only from the present at loc_4375B4): every source
 * pixel becomes a 2x2 block, the picture at the origin [0x476B30] (the base
 * origin plus the random shake offset the game adds each frame while the
 * shake flag [0x4513A4] is set -- earthquakes), rows pitch [0x476B28] apart.
 * In the 640x480 frame the black margins absorb the shake; with the mod on
 * the picture fills the whole 512x384 surface, so a shake writes outside it,
 * corrupting the heap (the DD object sits right before the surface buffer)
 * -- the crash on the first gameplay screen.  The call is replaced by this
 * (instruction_replacements.sci): with the mod off it writes exactly as the
 * original (the same 2x2 blocks at the same origin); with it on the picture
 * is drawn shifted geometrically by the shake components and clipped to the
 * surface -- the picture keeps shaking and the strips it uncovers stay black.
 *   edx: the destination, the surface base plus the origin
 *   ecx: the 256x192 source buffer
 */
#ifdef __cplusplus
extern "C"
#endif
uint32_t Game_DoubleBlit(uint32_t dst, uint32_t src)
{
    const uint32_t pitch = *(const uint32_t *)GAME_GUEST32_TO_PTR(0x476B28u);
    const int32_t origin = (int32_t)*(const uint32_t *)GAME_GUEST32_TO_PTR(0x476B30u);
    uint8_t *const dst_base = (uint8_t *)GAME_GUEST32_TO_PTR(dst - (uint32_t)origin);
    const uint8_t *const src_base = (const uint8_t *)GAME_GUEST32_TO_PTR(src);

    if (!game_frame_crop_active)
    {
        uint8_t *d = dst_base + origin;
        int sy, sx;

        for (sy = 0; sy < 192; sy++, d += 2 * (int)pitch - 512)
            for (sx = 0; sx < 256; sx++, d += 2)
            {
                const uint8_t p = src_base[sy * 256 + sx];

                d[0] = d[1] = d[pitch] = d[pitch + 1] = p;
            }
        return dst;
    }

    {
        /*
         * The picture is shifted geometrically by the shake components (the
         * base origin [0x47E720] plus the shake the game folded into
         * [0x476B30] -- Game_SetShake captured them separately): dest pixels
         * outside the shifted 512x384 picture stay black, so the shake shows
         * as a black strip on the side it shifts away from.  When the origin
         * is the base one (the shake flag is off, loc_40D400) there is no
         * shift, whatever the captured components hold.
         */
        const uint32_t height = *(const uint32_t *)GAME_GUEST32_TO_PTR(0x451900u + 0x88u);
        const int32_t base = (int32_t)*(const uint32_t *)GAME_GUEST32_TO_PTR(0x47E720u);
        const int32_t shx = (origin != base) ? game_shake_x : 0;
        const int32_t shy = (origin != base) ? game_shake_y : 0;
        uint32_t y, x;

        for (y = 0; y < height; y++)
        {
            const int32_t pic_y = (int32_t)y - shy;
            uint8_t *const row = dst_base + y * pitch;

            if (pic_y < 0 || pic_y >= 384)
            {
                memset(row, 0, pitch);
                continue;
            }
            {
                const uint8_t *const src_row = src_base + (pic_y / 2) * 256;

                for (x = 0; x < pitch; x++)
                {
                    const int32_t pic_x = (int32_t)x - shx;

                    row[x] = (pic_x < 0 || pic_x >= 512) ? 0 : src_row[pic_x / 2];
                }
            }
        }
        return dst;
    }
}

int Game_FrameCropConfig(const char *key, const char *value)
{
    if (strcasecmp(key, "Frame_Crop") != 0) return 0;
    if (strcasecmp(value, "on") == 0) game_frame_crop = 1;
    else if (strcasecmp(value, "off") == 0) game_frame_crop = 0;
    else fprintf(stderr, GAME_NAME ": unknown Frame_Crop: %s\n", value);
    return 1;
}

/* the item "Frame crop (next start)" of the port's panel: Frame_Crop of the
 * settings file; grey while $HOD_FRAME_CROP holds it */
static int frame_crop_item_active(void)
{
    return getenv(GAME_ENV("FRAME_CROP")) == NULL;
}

static void frame_crop_item_press(void)
{
    game_frame_crop = !game_frame_crop;
}

static const char *frame_crop_item_state(void)
{
    return game_frame_crop ? "on" : "off";
}

static const Game_OsdItem frame_crop_item = { "Frame crop (next start)", frame_crop_item_active, frame_crop_item_press, frame_crop_item_state, "Frame_Crop", NULL,
                                              NULL, NULL, NULL };

void Game_FrameCropOsdItems(void)
{
    Game_OsdAddItem(&frame_crop_item);
}
