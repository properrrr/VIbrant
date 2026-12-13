#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 generate_chirp.py
lld-link /lib /def:kernel32.def /machine:x64 /out:kernel32.lib
clang-cl /c /O2 /GS- /GR- /EHsc- /Zl /nologo /DWIN64 /D_WINDOWS /std:c++17 standalone.cpp /Fostandalone.obj
lld-link /nologo /dll /nodefaultlib /subsystem:windows /entry:DllMain /out:../VIbrant.dll /implib:VIbrant.lib standalone.obj kernel32.lib msvcrt.lib user32.lib
