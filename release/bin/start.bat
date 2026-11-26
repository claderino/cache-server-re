@echo off
REM Launch the reconstructed CacheDaemon with a console (the original requires a console window).
cd /d "%~dp0"
if "%~1"=="" (
  console_launch.exe CacheDaemon.exe --text
) else (
  console_launch.exe CacheDaemon.exe --text %*
)
