#!/bin/bash
# Starts the game with Steam's "Proton Experimental". usage: ./start-linux.sh "<game folder>" (without one: the folder above this one)
# PROTON_DIR: another Proton. STEAM_COMPAT_DATA_PATH: another prefix. F4RHI_... variables are passed on, e.g. F4RHI_DLSS=balanced
G=$(realpath "${1:-$(dirname "$(realpath "$0")")/..}"); [ -f "$G/Fallout4.exe" ] || { echo "No Fallout4.exe in $G. Give the game folder: ./start-linux.sh \"/path/to/Fallout 4\""; exit 1; }
for S in "$HOME/.local/share/Steam" "$HOME/.steam/steam" "$HOME/.var/app/com.valvesoftware.Steam/data/Steam"; do [ -d "$S/steamapps" ] && break; done
P=${PROTON_DIR:-$S/steamapps/common/Proton - Experimental}; [ -f "$P/proton" ] || { echo "Proton Experimental was not found. Install it in Steam: Library, Tools, \"Proton Experimental\"."; exit 1; }
export STEAM_COMPAT_CLIENT_INSTALL_PATH=$S STEAM_COMPAT_DATA_PATH=${STEAM_COMPAT_DATA_PATH:-$HOME/.local/share/fallout4-rt} STEAM_COMPAT_INSTALL_PATH=$G STEAM_COMPAT_APP_ID=0 SteamAppId=0 SteamGameId=0
export STEAM_COMPAT_MOUNTS="$G${STEAM_COMPAT_MOUNTS:+:$STEAM_COMPAT_MOUNTS}" F4RHI_HDR=${F4RHI_HDR:-0}; mkdir -p "$STEAM_COMPAT_DATA_PATH"; cd "$G" || exit 1
# First start: borderless at the screen's size (or RES=2560x1440); the game would take 1280x720. An existing settings file is never touched.
I="$STEAM_COMPAT_DATA_PATH/pfx/drive_c/users/steamuser/Documents/My Games/Fallout4"
if [ ! -e "$I/Fallout4Prefs.ini" ] && [ ! -e "$I/Fallout4Custom.ini" ]; then
  RES=${RES:-$(xrandr --current 2>/dev/null | grep ' connected' | sort -k3,3r | grep -m1 -oE '[0-9]+x[0-9]+\+' | tr -d +)}
  # without xrandr: the smallest connected screen, so that the window fits on any of them
  [ -n "$RES" ] || RES=$(for c in /sys/class/drm/card*-*; do [ "$(cat "$c/status" 2>/dev/null)" = connected ] && head -1 "$c/modes"; done | grep -oE '^[0-9]+x[0-9]+' | awk -Fx '{print $1*$2, $0}' | sort -n | awk 'NR==1{print $2}')
  if [ -n "$RES" ]; then mkdir -p "$I"; printf '[Display]\r\nbFull Screen=0\r\nbBorderless=1\r\niSize W=%s\r\niSize H=%s\r\n' "${RES%x*}" "${RES#*x}" > "$I/Fallout4Prefs.ini"; echo "Screen size: $RES (kept in $I/Fallout4Prefs.ini)"
  else echo "The screen size could not be read; start with RES=2560x1440 $0 ... to set it."; fi
fi
for R in "$S"/steamapps/common/SteamLinuxRuntime_4/_v2-entry-point; do [ -x "$R" ] && exec "$R" --verb=waitforexitandrun -- "$P/proton" waitforexitandrun "$G/Fallout4.exe"; done
exec "$P/proton" waitforexitandrun "$G/Fallout4.exe"
