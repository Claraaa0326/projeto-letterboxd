@echo off
cd /d "%~dp0funcoes"
gcc *.c -I"..\headers" -o "..\programa.exe"
if errorlevel 1 exit /b %errorlevel%
"..\programa.exe"