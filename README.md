# Heart of Darkness — a native port by static recompilation

A native port of the Windows game *Heart of Darkness* to Linux, Windows and Android. The
original `HODWIN32.EXE` is statically recompiled with [SR](https://github.com/M-HT/SR):
every instruction of the game becomes native code, and the game runs its own logic as it
did in Windows. What Windows and DirectX gave it comes from the port's runtime,
[SR-SDK](SR-SDK/README.md), on SDL2 and OpenGL.

The port is a work in progress: the menus, the movies and the game play.

No game data is included. The build and the game need your own copy of the game's CD.

## The original

| | |
|---|---|
| Game | *Heart of Darkness*, a cinematic platform game |
| Developer | Amazing Studio |
| Publisher | Infogrames |
| Year | 1998 (the rerelease of 2001 is the CD this port uses) |
| Platform | Windows 95/98, CD-ROM |
| Executable | `BIN/HODWIN32.EXE` on the CD (installed as `HODWIN32.EXE`), a PE32 GUI program: Microsoft Visual C++ |
| Graphics | DirectDraw, 8 bits: a 512×384 picture in a 640×480 mode, with black borders |
| Sound | DirectSound |
| Movies | Amazing Studio's PAF archive `PAF/HOD.PAF` (25 movies at 10 fps) |
| Timing | 80 ms frames (12.5 fps) in the game; 100 ms (10 fps) in the movies |
| Input | DirectInput: keyboard; winmm joystick (gamepad): the game's Configure Gamepad screen maps its buttons 1–8 to RUN, JUMP, FIRE and SPECIAL POWER |

## How the port works

- **Recompilation.** SR's Win32 recompiler (SRW) translates `HODWIN32.EXE` into llasm, an
  intermediate language. SR-SDK lowers it to LLVM IR, and LLVM compiles it for x86-64 and
  arm64. The game's data stays at the addresses it had in Windows
  (`guest_data_in_memory=yes` in `game/game.cfg`), and its threads share that memory
  (`-volatile-guest-memory`).
- **Win32 runtime** (SR-SDK `runtime/win32`): the windows and messages, the files, the
  registry, DirectDraw, DirectSound, DirectInput and the winmm joystick functions. The
  hooks of `game/Game_hooks.h` make the sound use a sound card's write cursor
  (`GAME_DSOUND_HARDWARE`), give the game the activation messages of a window
  (`GAME_WINAPI_ACTIVATE_APP_ON_IDLE`) and let its Exit game end the message loop
  (`GAME_WINAPI_DESTROY_MESSAGE`).
- **The registry.** `Game_WinStart` (`game/WinApi-game-impl.c`) writes the values the
  game's installer puts in `HKLM\SOFTWARE\Amazing Studio\Heart Of Darkness`, `PAF_PATH`
  and `VERSION`, so the game finds `PAF/HOD.PAF`.
- **Code the game writes at run time.** The shading loop of a rectangle (`loc_434820`,
  `loc_4348F4`) is code the game builds and calls; the port's C loop (`Game_ShadeRows`)
  takes its place (`instruction_replacements.sci`).
- **The game directory.** The CD's installer (`HeartOfDarkness.exe`, a Wise self-extracting
  ZIP) unpacks the levels; `HODWIN32.EXE` and `PAF/HOD.PAF` come from the disc
  (`game/distrib.cfg`). The disc has one data track: the movies and the sound are in the
  PAF archive.

## What works

- The game plays: the menus, the movies and the game, with sound.
- Linux (x86-64), Windows (x86-64; it also runs under Wine) and Android (arm64), where
  on-screen buttons stand in for the keys: the D-pad, JUMP, FIRE, RUN, SP, ESC, ENTER, Y
  and N (`game/Game_touchlayout.h`).
- The port's panel (F12): the size of the picture, the window or the full screen, the
  frame rate, the filter of the picture (`Display_Shader`), and the mod below; the
  settings are saved in `heart-of-darkness.cfg`.
- Gamepads, through SDL's game controller support, as the game's winmm joystick: the
  game's Configure Gamepad screen maps the pad's buttons A, B, X, Y, LB, RB, Back and
  Start (buttons 1–8) to RUN, JUMP, FIRE and SPECIAL POWER, and the D-pad moves between
  them. Checked with a virtual pad in the Configure Gamepad screen; playing with a pad is
  not checked yet.

![The main menu with the port's panel (F12)](docs/panel.jpg)

*The main menu with the port's panel (F12) over it.*

![On an Android phone: the first level with the port's on-screen buttons](docs/android.jpg)

*The first level on an Android phone, with the port's on-screen buttons.*

## Mods

By default the port looks and plays as the original. A mod is a key of
`heart-of-darkness.cfg`, off by default, switched in the panel too.

| Key | What it does |
|---|---|
| `Frame_Crop` | The game draws its 512×384 picture in the middle of a 640×480 mode, with black borders of 64 pixels at the sides and 48 at the top and bottom; with the mod the game asks DirectDraw for 512×384 instead and the picture fills the whole surface (`on`; also the panel's item "Frame crop (next start)"): a shake of the screen (the earthquakes) shifts the picture and leaves a black strip on the side it moves away from. From the next start, since the game asks the mode once. `$HOD_FRAME_CROP` overrides the file and the panel. |

![The Frame_Crop mod: the original picture with its black borders, and the picture filling the whole screen](docs/frame-crop.gif)

*`Frame_Crop`: the original 640×480 mode with the black borders, then the 512×384 mode the mod asks for.*

## Not done yet

- The game has not been played from start to end; a complete playthrough is not checked.
- Gamepads have been checked only in the Configure Gamepad screen (with a virtual pad);
  playing with one is not checked yet.

## Building

Requirements: Python 3, SCons, GCC or Clang, LLVM's `opt` and `llc`, SDL2 and SDL2_mixer;
MinGW-w64 for Windows; the Android SDK and NDK for Android (see
[SR-SDK's README](SR-SDK/README.md#requirements)).

The recompiler reads `HODWIN32.EXE` from the CD, so the image is needed for the build as
well. Put it where `image=` of [`game/distrib.cfg`](game/distrib.cfg) points, beside the
repository: `../iso/Heart of Darkness (Europe) (Rerelease).iso`. The build checks the
executable against the SHA-256 in `game/recomp/`.

```sh
git clone --recursive <this repository>
cd heart_of_darkness-recomp
make linux      # build/bin/x64-linux/heart-of-darkness-x64
make windows    # MinGW-w64 cross build, with the SDL DLLs
make apk        # Android, arm64
make distrib    # the release archives, in build/distrib/
```

## Running

```sh
./run-sdl.sh            # the Linux build
./run-sdl-wine.sh       # the Windows build under Wine
./run-orig-wine.sh      # the original HODWIN32.EXE under Wine, for comparison
```

The launchers run the game on `build/distrib/data`: the files the CD's installer makes,
`HODWIN32.EXE` and `PAF/HOD.PAF`; `make distrib-data` makes it from the image. The port
writes into `build/run`.

The port's environment variables have the prefix `HOD_`: `HOD_FRAME_CROP`, `HOD_SHADER`,
`HOD_FPS`, `HOD_CD_IMAGE`, `HOD_DATA_DIR`, `HOD_WRITE_ROOT`.

## License

The code of this repository is under the MIT license: see [`LICENSE`](LICENSE). SR-SDK
and SR are under the MIT license as well: see `SR-SDK/LICENSE` and `SR-SDK/NOTICE.md`.
SR is by Roman Pauer; this port stands on it.

*Heart of Darkness* itself, its executable and its data belong to their owners and are not
part of this repository.
