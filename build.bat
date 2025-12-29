@echo off
REM ============================================================
REM FRAGILE Build Script
REM "Fra-GEE-lay... it must be Italian!"
REM
REM Run this from a Visual Studio Developer Command Prompt
REM ============================================================

echo.
echo   FRAGILE Build Script
echo   ====================
echo.
echo   Compiling with security protections DISABLED for fuzzing:
echo     /Od         - Disable optimizations
echo     /Zi         - Generate PDB debug info
echo     /GS-        - Disable Buffer Security Check (stack cookies)
echo     /sdl-       - Disable additional security checks
echo     /DYNAMICBASE:NO - Disable ASLR
echo     /NXCOMPAT:NO    - Disable DEP
echo     /FIXED          - Fixed base address
echo.

cl.exe /Od /Zi /GS- /sdl- /D_CRT_SECURE_NO_WARNINGS fragile.cpp /Fe:fragile.exe /link /DYNAMICBASE:NO /NXCOMPAT:NO /FIXED

if %ERRORLEVEL% EQU 0 (
    echo.
    echo   [+] Build successful: fragile.exe
    echo.
    echo   Next steps:
    echo     1. Run: python seed.py
    echo     2. Test: fragile.exe seeds\valid.frg
    echo     3. Crash: fragile.exe crash_test.frg
    echo     4. Fuzz with CERT BFF using seeds\ directory
    echo.
) else (
    echo.
    echo   [!] Build failed. Make sure you're running from
    echo       a Visual Studio Developer Command Prompt.
    echo.
)
