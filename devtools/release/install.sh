#!/bin/sh
# Installs into your Fallout 4 folder. usage: ./install.sh [--uninstall] [game folder]
command -v python3 >/dev/null || { echo "python3 is needed. Install it with your distribution's package manager."; exit 1; }
exec python3 -I "$(dirname "$(realpath "$0")")/files/install.py" "$@"
