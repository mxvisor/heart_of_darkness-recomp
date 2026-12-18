/* What SR-SDK's runtime asks of this game.  Every hook is optional: see the
 * #ifndef defaults in SR-SDK/runtime/ for the full list. */

#ifndef _GAME_HOOKS_H_INCLUDED_
#define _GAME_HOOKS_H_INCLUDED_

/* the original's file name (argv[0] of the guest) */
#define GAME_MAIN_FILENAME "HODWIN32.EXE"

/* the game's name in the port's messages */
#define GAME_NAME "heart of darkness"
/* the port's environment variables: GAME_ENV("CD_IMAGE") is $HOD_CD_IMAGE */
#define GAME_ENV(name) "HOD_" name

/* the exports the game asks for with GetProcAddress: DirectInputCreateA, the
 * name it looks for in DINPUT.DLL beside its import table's DirectInputCreateA */
#define GAME_EXTRA_PROCS(X) X(DirectInputCreateA)

/* Game_winmain.c: after the winapi layer is up (WinApi-game-impl.c) */
void Game_WinStart(void);
#define GAME_WIN_START() Game_WinStart()

/* the port has no window of its own: the game waits for the activation messages
 * that a real window would get (see runtime/win32/README.md) */
#define GAME_WINAPI_ACTIVATE_APP_ON_IDLE 1


/* DirectSound as a sound card's driver: the game waits for the write cursor (a
 * hardware cursor ahead of the play cursor), not for the end of what it wrote */
#define GAME_DSOUND_HARDWARE 1

/* Exit game of the menu: the game's thread asks the window (WM_COMMAND 5), which waits for
 * the thread to end and calls DestroyWindow; the window procedure answers WM_DESTROY with
 * PostQuitMessage, and that ends the message loop */
#define GAME_WINAPI_DESTROY_MESSAGE 1

/* the black borders around the picture (WinApi-game-impl.c): the mod asks
 * DirectDraw for 512x384 instead of 640x480; off by default, turned on by
 * Frame_Crop of the settings file or the panel's item from the next start
 * ($HOD_FRAME_CROP overrides both) */
int Game_FrameCropConfig(const char *key, const char *value);
#define GAME_CONFIG_KEY(key, value) Game_FrameCropConfig(key, value)
void Game_FrameCropOsdItems(void);
#define GAME_OSD_ITEMS() Game_FrameCropOsdItems()

#endif /* _GAME_HOOKS_H_INCLUDED_ */
