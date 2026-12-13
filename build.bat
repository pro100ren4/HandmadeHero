@echo off
setlocal

set "ROOT=%~dp0"
set "SDL=%ROOT%vendor\SDL3-3.4.22"
set "OUT=%ROOT%build"

set CommonCompilerFlags=/nologo /std:c++20 /EHsc /Zi /Od /MTd /W4 /D_CRT_SECURE_NO_WARNINGS
set IncludeFlags=/I%SDL%\include /I%ROOT%include
set OutputFlags=/Fe:%OUT%\hm_hero.exe /Fo:%OUT%\\ /Fd:%OUT%\hm_hero.pdb
set LinkerFlags=/link /DEBUG:FULL /INCREMENTAL:NO /LIBPATH:%SDL%\lib\x64 SDL3.lib user32.lib shell32.lib advapi32.lib

if not exist "%OUT%" mkdir "%OUT%"

cl ^
  %CommonCompilerFlags% ^
  %IncludeFlags% ^
  "%ROOT%src\sdl3_handmade.cpp" ^
  %OutputFlags% ^
  %LinkerFlags%

copy /Y "%SDL%\lib\x64\SDL3.dll" "%OUT%\SDL3.dll" >nul

exit /b 0

