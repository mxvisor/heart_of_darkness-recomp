#!/usr/bin/env bash
# Run the Windows build of the port (heart of darkness) under Wine.
# Options, environment and the layout of the data: SR-SDK/tools/run_common.sh (--help).
set -euo pipefail
GAME_REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$GAME_REPO/SR-SDK/tools/run_common.sh"

PROG=heart-of-darkness
ENVP=HOD
DATA_MARKER=HODWIN32.EXE                    # a file the game directory (build/distrib/data) must hold

run_wine "$@"
