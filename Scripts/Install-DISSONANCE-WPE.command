#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
ROOT="$PWD"
[[ $(uname -s) == Darwin ]] || { echo 'macOS only'; exit 1; }
mkdir -p "$HOME/Library/Logs"
LOG="$HOME/Library/Logs/DISSONANCE-WPE-0.2.2-install.log"
USE_COLOR=0
[[ -t 1 && "${TERM:-dumb}" != dumb ]] && USE_COLOR=1
exec > >(tee -a "$LOG") 2>&1
paint() {
  local color="$1"; shift
  if [[ "$USE_COLOR" == 1 ]]; then printf '\033[%sm%s\033[0m\n' "$color" "$*"; else printf '%s\n' "$*"; fi
}
rule() { paint '90' '----------------------------------------------------------'; }
banner() {
  printf '\n'
  rule
  paint '1;97' '███  ███ ████ ████  ██  █  █  ██  █  █  ███ ████
█  █  █  █    █    █  █ ██ █ █  █ ██ █ █    █   
█  █  █  ████ ████ █  █ █ ██ ████ █ ██ █    ███ 
█  █  █     █    █ █  █ █  █ █  █ █  █ █    █   
███  ███ ████ ████  ██  █  █ █  █ █  █  ███ ████'
  paint '33' 'B L A C K   E D I T I O N'
  paint '90' 'ADAPTIVE VOCAL DEREVERBERATION / macOS UNIVERSAL'
  paint '37' 'WPE / ALPHA 0.2.2'
  rule
}
status() { paint '32' "[ OK ] $*"; }
warn() { paint '33' "[ !! ] $*"; }
TMP=$(mktemp -d)
system_install=0
install_cmd() { if [[ $system_install == 1 ]]; then sudo "$@"; else "$@"; fi; }
pending_dest=''
pending_backup=''
rollback_pending() {
  if [[ -n "$pending_dest" ]]; then
    install_cmd rm -rf "$pending_dest"
    if [[ -n "$pending_backup" && -e "$pending_backup" ]]; then
      install_cmd mv "$pending_backup" "$pending_dest"
    fi
    pending_dest=''
    pending_backup=''
  fi
}
cancel_install() {
  trap '' INT TERM
  rollback_pending
  printf '\n[ CANCELLED ] Installation stopped. Previously completed formats remain installed.\n'
  exit 130
}
trap 'rollback_pending; rm -rf "$TMP"' EXIT
trap cancel_install INT TERM
trap 'rollback_pending; echo "Installation failed. See $LOG"; read -r -p "Press Enter to close" _ || true' ERR
banner
if pgrep -x 'FL Studio' >/dev/null; then echo 'Close FL Studio first.'; read -r -p 'Press Enter to close' _; exit 1; fi
if pgrep -x 'Logic Pro' >/dev/null; then echo 'Close Logic Pro first.'; read -r -p 'Press Enter to close' _; exit 1; fi
paint '33' 'SELECT PLUGIN FORMAT'
paint '37' '  [1] VST3   / FL Studio'
paint '37' '  [2] AU     / Logic Pro'
paint '37' '  [3] BOTH   / Universal installation'
paint '90' '  [0] CANCEL INSTALLATION'
rule
read -r -p 'Select format [1/2/3/0]: ' choice
case "$choice" in
  1) formats=(VST3);;
  2) formats=(AU);;
  3) formats=(VST3 AU);;
  0) cancel_install;;
  *) echo 'Invalid selection'; exit 1;;
esac
paint '33' 'SELECT INSTALL LOCATION'
paint '37' '  [1] System-wide / Library (recommended for FL Studio)'
paint '37' '  [2] Current user / Home Library'
paint '90' '  [0] CANCEL'
read -r -p 'Location [1/2/0, default 1]: ' location
case "${location:-1}" in
  1) install_root=/Library/Audio/Plug-Ins; system_install=1;;
  2) install_root="$HOME/Library/Audio/Plug-Ins";;
  0) cancel_install;;
  *) echo 'Invalid location'; exit 1;;
esac
printf 'Use only bundles downloaded from your trusted DISSONANCE GitHub Actions run.\n'
read -r -p 'Install, locally sign and remove quarantine from these plugins only? [y/N] ' answer
[[ "$answer" == y || "$answer" == Y ]] || cancel_install
# Check every requested payload before changing any installed bundle.
for format in "${formats[@]}"; do
  if [[ $format == VST3 ]]; then name="DISSONANCE WPE.vst3"; else name="DISSONANCE WPE.component"; fi
  if [[ ! -d "$ROOT/$name" && ! -f "$ROOT/DISSONANCE-WPE-0.2.2-macOS-$format.zip" ]]; then
    shopt -s nullglob
    candidates=("$ROOT"/DISSONANCE-WPE-v*-macOS-"$format".zip)
    shopt -u nullglob
    if [[ ${#candidates[@]} -ne 1 ]]; then
      warn "Missing or ambiguous $format payload in $ROOT. Extract the complete installer ZIP."
      read -r -p 'Press Enter to close' _ || true
      exit 1
    fi
  fi
done
if [[ $system_install == 1 ]]; then sudo -v; fi
found=0
for format in "${formats[@]}"; do
  if [[ $format == VST3 ]]; then name="DISSONANCE WPE.vst3"; folder=VST3; else name="DISSONANCE WPE.component"; folder=Components; fi
  archive="$ROOT/DISSONANCE-WPE-0.2.2-macOS-$format.zip"
  source="$ROOT/$name"
  if [[ ! -f "$archive" && ! -d "$source" ]]; then
    shopt -s nullglob
    candidates=("$ROOT"/DISSONANCE-WPE-v*-macOS-"$format".zip)
    shopt -u nullglob
    if [[ ${#candidates[@]} -eq 1 ]]; then archive="${candidates[0]}"; fi
    if [[ ${#candidates[@]} -gt 1 ]]; then echo "Multiple $format archives; keep only the intended release."; exit 1; fi
  fi
  if [[ -f "$archive" ]]; then
    mkdir -p "$TMP/$format"
    ditto -x -k "$archive" "$TMP/$format"
    source="$TMP/$format/$name"
  fi
  [[ -d "$source" ]] || { echo "Missing selected $format bundle in $ROOT. Extract the complete installer archive first."; exit 1; }
  found=1
  stage="$TMP/stage-$format/$name"
  mkdir -p "$(dirname "$stage")"
  ditto "$source" "$stage"
  exe=$(/usr/libexec/PlistBuddy -c 'Print CFBundleExecutable' "$stage/Contents/Info.plist")
  [[ "$exe" != */* && -n "$exe" ]]
  binary="$stage/Contents/MacOS/$exe"
  lipo -info "$binary"
  lipo "$binary" -verify_arch x86_64 arm64
  codesign --force --sign - "$stage"
  codesign --verify --deep --strict --verbose=2 "$stage"
  xattr -dr com.apple.quarantine "$stage" 2>/dev/null || true
  dest="$install_root/$folder/$name"
  install_cmd mkdir -p "$(dirname "$dest")"
  if [[ -e "$dest" || -L "$dest" ]]; then
    backup="$install_root/../DISSONANCE WPE Installer Backups/$(date +%Y%m%d-%H%M%S)-$$/$folder"
    install_cmd mkdir -p "$backup"
    install_cmd mv "$dest" "$backup/"
    pending_backup="$backup/$name"
    echo "Previous bundle backed up: $backup"
  fi
  pending_dest="$dest"
  install_cmd ditto "$stage" "$dest"
  test -x "$dest/Contents/MacOS/$exe"
  lipo "$dest/Contents/MacOS/$exe" -verify_arch x86_64 arm64
  codesign --verify --deep --strict --verbose=2 "$dest"
  pending_dest=""
  pending_backup=""
  status "Installed: $dest"
  for other in "/Library/Audio/Plug-Ins/$folder/$name" "$HOME/Library/Audio/Plug-Ins/$folder/$name"; do
    if [[ "$other" != "$dest" && -e "$other" ]]; then warn "Duplicate exists: $other"; fi
  done
done
if [[ $found == 0 ]]; then echo 'No plugin bundles found. Place the original VST3/AU ZIP files beside this script.'; read -r -p 'Press Enter to close' _; exit 1; fi
if [[ "$choice" == 2 || "$choice" == 3 ]]; then
  rule
  paint '33' 'AUDIO UNIT VALIDATION'
  killall AudioComponentRegistrar 2>/dev/null || true
  for attempt in {1..12}; do
    if auval -a 2>/dev/null | grep -E '^ *aufx +Dwpe +Dson([[:space:]]|$)' >/dev/null; then break; fi
    sleep 5
  done
  if auval -v aufx Dwpe Dson > "$TMP/auval.log" 2>&1 && grep -q 'AU VALIDATION SUCCEEDED' "$TMP/auval.log"; then
    cat "$TMP/auval.log"
    status 'AU VALIDATION PASS'
  else
    cat "$TMP/auval.log"
    warn "AU installed but validation FAILED. Open Logic Pro > Settings > Plug-in Manager > Reset & Rescan Selection. See $LOG"
    read -r -p 'Press Enter to close' _ || true
    exit 2
  fi
fi
if [[ "$choice" == 1 || "$choice" == 3 ]]; then echo 'VST3 installed and signature/architectures verified. Open FL Studio > Options > Manage plugins. Enable Verify plugins and Rescan previously verified plugins / Rescan plugins with errors, then Find installed plugins.'; fi
if [[ "$choice" == 2 || "$choice" == 3 ]]; then echo 'Open Logic Pro > Settings > Plug-in Manager; find DISSONANCE WPE under Dissonance.'; fi
rule
status 'INSTALLATION COMPLETE'
paint '90' 'Host runtime testing is still required.'
paint '90' "Log: $LOG"
rule
read -r -p 'Press Enter to close' _
