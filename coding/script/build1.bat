@echo off
setlocal enabledelayedexpansion

echo ========================================
echo    TypingGame Project Build Script
echo ========================================

where cmake >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] CMake not found.
    exit /b 1
)

set THIRDPARTY_PATH=D:\thirdparty_install
if not exist "%THIRDPARTY_PATH%" (
    echo [ERROR] Third-party path not found: %THIRDPARTY_PATH%
    exit /b 1
)

set PROJECT_ROOT=%~dp0..
cd /d "%PROJECT_ROOT%"

set BUILD_DIR=..\build
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"

echo [1/8] Configuring CMake...
cmake ..\Coding -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="%THIRDPARTY_PATH%/vcpkg/installed/x64-windows"
if %errorlevel% neq 0 ( exit /b 1 )

echo [2/8] Building Release...
cmake --build . --config Release
if %errorlevel% neq 0 ( exit /b 1 )

echo [3/8] Deploying Qt with windeployqt...
set RELEASE_DIR=%PROJECT_ROOT%\..\build\src\Release
set QT_BIN_DIR=%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\tools\qt5\bin
if exist "%QT_BIN_DIR%\windeployqt.exe" (
    "%QT_BIN_DIR%\windeployqt.exe" --no-translations --no-compiler-runtime "%RELEASE_DIR%\TypingGame.exe"
) else (
    echo [WARNING] windeployqt not found. Copying basic DLLs...
    xcopy /Y /D "%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\bin\Qt5Core.dll" "%RELEASE_DIR%\" >nul
    xcopy /Y /D "%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\bin\Qt5Gui.dll" "%RELEASE_DIR%\" >nul
    xcopy /Y /D "%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\bin\Qt5Widgets.dll" "%RELEASE_DIR%\" >nul
    xcopy /Y /D "%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\bin\Qt5Multimedia.dll" "%RELEASE_DIR%\" >nul
)

echo [4/8] Copying platform plugin...
set QT_PLUGINS=%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\plugins
if not exist "%RELEASE_DIR%\platforms" mkdir "%RELEASE_DIR%\platforms"
xcopy /Y /D "%QT_PLUGINS%\platforms\qwindows.dll" "%RELEASE_DIR%\platforms\" >nul
if errorlevel 1 (
    echo [ERROR] Failed to copy qwindows.dll!
    exit /b 1
) else (
    echo   Platform plugin copied.
)

echo [5/8] Copying audio plugins...
if exist "%QT_PLUGINS%\mediaservice" (
    if not exist "%RELEASE_DIR%\mediaservice" mkdir "%RELEASE_DIR%\mediaservice"
    xcopy /E /Y /D "%QT_PLUGINS%\mediaservice\*.dll" "%RELEASE_DIR%\mediaservice\" >nul
)
if exist "%QT_PLUGINS%\audio" (
    if not exist "%RELEASE_DIR%\audio" mkdir "%RELEASE_DIR%\audio"
    xcopy /E /Y /D "%QT_PLUGINS%\audio\*.dll" "%RELEASE_DIR%\audio\" >nul
)

echo [6/8] Copying runtime dependencies (pcre, libpng, icu, vc++...
set QT_BIN=%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\bin
if exist "%QT_BIN_DIR%\pcre2-16.dll" (
    xcopy /Y /D "%QT_BIN_DIR%\pcre2-16.dll" "%RELEASE_DIR%\" >nul
    echo   - pcre2-16.dll
)
if exist "%QT_BIN_DIR%\libpng16.dll" (
    xcopy /Y /D "%QT_BIN_DIR%\libpng16.dll" "%RELEASE_DIR%\" >nul
    echo   - libpng16.dll
)
if exist "%QT_BIN_DIR%\zlib1.dll" (
    xcopy /Y /D "%QT_BIN_DIR%\zlib1.dll" "%RELEASE_DIR%\" >nul
    echo   - zlib1.dll
)
if exist "%QT_BIN_DIR%\icudt*.dll" (
    xcopy /Y /D "%QT_BIN_DIR%\icudt*.dll" "%RELEASE_DIR%\" >nul
    xcopy /Y /D "%QT_BIN_DIR%\icuin*.dll" "%RELEASE_DIR%\" >nul
    xcopy /Y /D "%QT_BIN_DIR%\icuuc*.dll" "%RELEASE_DIR%\" >nul
    echo   - icu*.dll
)
if exist "%QT_BIN_DIR%\msvcp140.dll" (
    xcopy /Y /D "%QT_BIN_DIR%\msvcp140.dll" "%RELEASE_DIR%\" >nul
    xcopy /Y /D "%QT_BIN_DIR%\vcruntime140.dll" "%RELEASE_DIR%\" >nul
    echo   - VC++ runtime
)

echo [7/8] Copying extra Qt libs (freetype, harfbuzz, jpeg, etc.)...
set QT_BIN=%THIRDPARTY_PATH%\vcpkg\installed\x64-windows\bin
for %%F in (
    freetype.dll
    harfbuzz.dll
    jpeg62.dll
    tiff.dll
    libwebp.dll
    libwebpdecoder.dll
    libwebpdemux.dll
    libwebpmux.dll
    lz4.dll
    zstd.dll
    double-conversion.dll
    libcrypto-3-x64.dll
    libssl-3-x64.dll
    bz2.dll
    brotlicommon.dll
    brotlidec.dll
    brotlienc.dll
) do (
    if exist "%QT_BIN%\%%F" (
        xcopy /Y /D "%QT_BIN%\%%F" "%RELEASE_DIR%\" >nul
        echo   - %%F
    )
)

echo [8/8] Build completed!
echo Executable: %RELEASE_DIR%\TypingGame.exe

set /p RUN="Run the game now? (y/n): "
if /i "%RUN%"=="y" (
    start "" "%RELEASE_DIR%\TypingGame.exe"
)

endlocal