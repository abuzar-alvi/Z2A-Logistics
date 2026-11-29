@echo off
setlocal
set "APP_DIR=%~dp0app"
if not exist "%APP_DIR%\Z2A_Logistics.exe" (
  echo Z2A Logistics could not be found. Keep the app folder beside this launcher.
  pause
  exit /b 1
)
start "" "%APP_DIR%\Z2A_Logistics.exe"
endlocal
