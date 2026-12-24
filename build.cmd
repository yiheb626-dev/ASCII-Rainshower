@echo off
cd /d "%~dp0"
g++ -std=c++17 -O3 -static -finput-charset=UTF-8 -mwindows src\player.cpp -o Rainshower.exe -lopengl32 -lgdi32 -lgdiplus -lole32 -lxaudio2_9 -luser32
exit /b %errorlevel%

