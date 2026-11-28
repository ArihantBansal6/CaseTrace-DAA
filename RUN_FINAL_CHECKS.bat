@echo off
cd /d "%~dp0"
call BUILD_AND_TEST.bat
if errorlevel 1 exit /b 1
echo Building legal path context check...
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude tools/test_legal_path.c src/legal_data.c -o test_legal_path.exe
if errorlevel 1 exit /b 1
echo Running legal path context check...
test_legal_path.exe
if errorlevel 1 exit /b 1
echo ALL FINAL CHECKS COMPLETED.
exit /b 0
