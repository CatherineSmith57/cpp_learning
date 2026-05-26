@echo off
g++ *.cpp -o program -O2 -Wall -std=c++17
if %ERRORLEVEL% EQU 0 (
    echo 编译成功！
    echo.
    program.exe
) else (
    echo 编译失败！
    pause
)