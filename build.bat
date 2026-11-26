@echo off
rem ============================================================
rem build.bat  -  compile and run one .cpp in this folder
rem usage:  build FileName.cpp
rem 2026-11-10: auto-detect Visual Studio + Windows SDK
rem   - vswhere first, then known install paths
rem   - ucrt/um/shared include+lib are always prepended,
rem     because VsDevCmd on this machine does not set them
rem ============================================================
chcp 65001 >nul
setlocal enabledelayedexpansion

rem ---- 1. locate Visual Studio ----
set "VSPATH="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
  for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
)
if not defined VSPATH (
  for %%p in (
    "G:\Microsoft Visual Studio2026\Community"
    "C:\Program Files\Microsoft Visual Studio\18\Community"
    "C:\Program Files\Microsoft Visual Studio\2022\Community"
  ) do if not defined VSPATH if exist "%%~p\Common7\Tools\VsDevCmd.bat" set "VSPATH=%%~p"
)
if not defined VSPATH (
  echo [build] Visual Studio with MSVC not found.
  exit /b 1
)
echo [build] VS: %VSPATH%

call "%VSPATH%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul 2>&1
if errorlevel 1 (
  echo [build] VsDevCmd failed.
  exit /b 1
)

rem ---- 2. Windows SDK: always prepend ucrt / um / shared ----
set "SDKROOT="
for %%k in ("G:\Windows Kits\10" "%ProgramFiles(x86)%\Windows Kits\10") do (
  if not defined SDKROOT if exist "%%~k\Include" set "SDKROOT=%%~k"
)
if defined SDKROOT (
  for /d %%v in ("!SDKROOT!\Include\10.*") do set "SDKVER=%%~nxv"
)
if defined SDKVER (
  echo [build] SDK: !SDKROOT! !SDKVER!
  set "INCLUDE=!SDKROOT!\Include\!SDKVER!\ucrt;!SDKROOT!\Include\!SDKVER!\um;!SDKROOT!\Include\!SDKVER!\shared;!INCLUDE!"
  set "LIB=!SDKROOT!\Lib\!SDKVER!\ucrt\x64;!SDKROOT!\Lib\!SDKVER!\um\x64;!LIB!"
) else (
  echo [build] Windows SDK not found, build may fail.
)

rem ---- 3. compile ----
cl /nologo /EHsc /utf-8 /D_CRT_SECURE_NO_WARNINGS /std:c++17 /Zc:__cplusplus /W4 %*
if errorlevel 1 exit /b 1

rem ---- 4. run ----
if exist "%~dpn1.exe" (
  "%~dpn1.exe"
) else (
  echo [build] exe not produced.
  exit /b 1
)
