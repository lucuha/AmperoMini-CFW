@echo off
setlocal
set "packCodePage="
for /f "tokens=2 delims=:" %%C in ('chcp') do set "packCodePage=%%C"
chcp 65001 >nul
echo 开始打包 Ampero Mini USB 固件...
where.exe py.exe >nul 2>nul
if errorlevel 1 (
    python "%~dp0pack_usb.py" %*
) else (
    py -3 "%~dp0pack_usb.py" %*
)
set "packStatus=%errorlevel%"
if "%packStatus%"=="0" (
    echo 打包结束。
) else (
    echo 打包失败，错误码为 %packStatus%。请查看上方错误信息。
)
echo 请按任意键退出...
pause >nul
if defined packCodePage chcp %packCodePage% >nul
exit /b %packStatus%
