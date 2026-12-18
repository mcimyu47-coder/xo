@echo off
REM MinGW (g++) bilan yig'ish. Natija: krestik.exe
g++ -std=c++17 -O2 -Wall -mwindows -static main.cpp game.cpp logic.cpp render.cpp -o krestik.exe -lgdi32 -luser32
if %errorlevel%==0 (echo OK: krestik.exe tayyor) else (echo XATO)
pause
