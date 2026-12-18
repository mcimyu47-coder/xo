@echo off
REM Visual Studio (Developer Command Prompt) bilan yig'ish
cl /EHsc /std:c++17 /O2 main.cpp game.cpp logic.cpp render.cpp /Fe:krestik.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib
pause
