@echo off
set QT_BIN=D:\thirdparty_install\vcpkg\installed\x64-windows\bin
set PATH=%QT_BIN%;%PATH%

echo Running unit tests...
cd /d D:\wps-homework\KDevelop-Train\build\src\tests\Release
saveapple_tests.exe

echo.
echo Running command-line test...
cd /d D:\wps-homework\KDevelop-Train\build\src\Release
TypingGameConsole.exe --level 3 --input "A,B,C,D,E,F,G,H,I,J"

pause