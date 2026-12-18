@echo off
setlocal
echo Upgrading the connected ESPeeps display to version 4.0.4.
py -3.14 "%~dp0tools\update.py" --install
if errorlevel 1 echo Please check the message above and the installation notes in README.md.
pause
