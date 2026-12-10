@echo off
setlocal
where.exe py.exe >nul 2>nul
if errorlevel 1 (
    python "%~dp0effects\build_effects.py" %*
) else (
    py -3 "%~dp0effects\build_effects.py" %*
)
set "effectsStatus=%errorlevel%"
if not "%effectsStatus%"=="0" echo Effect build failed (%effectsStatus%). See the messages above.
echo Press any key to exit...
pause >nul
exit /b %effectsStatus%
