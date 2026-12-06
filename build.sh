#!/bin/sh
# Gereken: python3, pip install ziglang, makensis (NSIS 3)
set -e
cd "$(dirname "$0")"
python3 araclar/payload_uret.py
cd kurulum
python3 -m ziglang cc -target x86_64-windows-gnu -O2 -s -municode -Wl,--subsystem,windows \
  -o patcher.exe patcher.c patcher.rc -lshell32 -ladvapi32
makensis -V2 kurulum.nsi
echo "Hazır: kurulum/CornerCutters_Turkce_Yama_Kurulum.exe"
