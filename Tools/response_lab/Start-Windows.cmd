@echo off
setlocal
where uv.exe >nul 2>&1
if errorlevel 1 (
  echo Install uv first: winget install --id astral-sh.uv --exact
  echo After installing, reopen your terminal and run this launcher again.
  pause
  exit /b 1
)
uv run --project "%~dp0." --managed-python --locked python "%~dp0app.py" %*
set "LAB_EXIT=%errorlevel%"
if not "%LAB_EXIT%"=="0" pause
exit /b %LAB_EXIT%
