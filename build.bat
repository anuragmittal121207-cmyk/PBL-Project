@echo off
echo Building UniPlan...
gcc -std=c11 -Wall -Wextra -pedantic -mwindows main.c scheduler.c -o UniPlan.exe
if errorlevel 1 (
    echo.
    echo Build failed. Check the error messages above.
    pause
    exit /b 1
)
echo.
echo Build successful! Starting UniPlan...
UniPlan.exe
