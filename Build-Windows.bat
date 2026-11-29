@echo off
setlocal
cmake -S "%~dp0source\QtLogisticsApp" -B "%~dp0build"
if errorlevel 1 exit /b %errorlevel%
cmake --build "%~dp0build" --config Release
if errorlevel 1 exit /b %errorlevel%
ctest --test-dir "%~dp0build" --output-on-failure
if errorlevel 1 exit /b %errorlevel%
echo Build complete. The executable is in the build folder.
endlocal
