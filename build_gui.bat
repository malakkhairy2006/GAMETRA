@echo off
cd /d "%~dp0"
where ninja >nul 2>&1 && (set GEN=-G Ninja) || (set GEN=-G "MinGW Makefiles")
cmake -S . -B build %GEN% -DCMAKE_BUILD_TYPE=Release || goto fail
cmake --build build --config Release || goto fail
start "" gametra_gui.exe
exit /b
:fail
echo Build failed. Copy the error above.
pause
