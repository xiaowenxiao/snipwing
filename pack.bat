@echo off
setlocal
cd /d "%~dp0"
rem Only ship native binaries. OCR is downloaded separately with upstream notices.
for %%f in (snipwing.exe snipwing.com snipwing_win_setup_amd64.exe) do if not exist build\%%f exit /b 1
set "VERSION="
for /f "delims=" %%v in ('powershell.exe -NoProfile -Command "(Get-Item -LiteralPath 'build/snipwing.exe').VersionInfo.ProductVersion"') do set "VERSION=%%v"
if not defined VERSION exit /b 1
set "D=build\release\v%VERSION%"
if not exist "%D%" mkdir "%D%" || exit /b 1
copy /y build\snipwing.exe "%D%\snipwing_%VERSION%_portable_x64.exe" >nul || exit /b 1
copy /y build\snipwing_win_setup_amd64.exe "%D%\snipwing_%VERSION%_win_setup_amd64.exe" >nul || exit /b 1
copy /y LICENSE "%D%\LICENSE.txt" >nul || exit /b 1
powershell.exe -NoProfile -Command "$ErrorActionPreference='Stop'; Set-Location $env:D; Get-ChildItem -File snipwing_*.exe | Sort-Object Name | ForEach-Object { [BitConverter]::ToString([Security.Cryptography.SHA256]::Create().ComputeHash([IO.File]::ReadAllBytes($_.FullName))).Replace('-','').ToLowerInvariant() + '  ' + $_.Name } | Set-Content -Encoding ASCII SHA256SUMS.txt" || exit /b 1
echo %D%
