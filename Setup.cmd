@echo off
setlocal
cd /d "%~dp0"
set "ENGINE=%~1"
if not defined ENGINE if exist "D:\EpicGames\UE_5.7\UE_5.7\Engine\Build\BatchFiles\Build.bat" set "ENGINE=D:\EpicGames\UE_5.7\UE_5.7"
if not defined ENGINE for /f "tokens=2,*" %%A in ('reg query "HKLM\SOFTWARE\EpicGames\Unreal Engine\5.7" /v InstalledDirectory 2^>nul') do set "ENGINE=%%B"
if not defined ENGINE set "ENGINE=D:\EpicGames\UE_5.7"
set "BUILD=%ENGINE%\Engine\Build\BatchFiles\Build.bat"
set "PROJECT=%CD%\ZombieGame.uproject"
if not exist "%BUILD%" (
    echo UE 5.7 not found. Usage: Setup.cmd "D:\EpicGames\UE_5.7\UE_5.7"
    exit /b 1
)
if /i "%~2"=="open" if exist "Binaries\Win64\UnrealEditor-ZombieGame.dll" goto openEditor
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto missingTools
"%VSWHERE%" -products * -version "[17.14,18.0)" -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath | findstr /r "." >nul
if errorlevel 1 goto missingTools
call "%BUILD%" -ProjectFiles -Project="%PROJECT%" -Game -Engine -VSCode
if errorlevel 1 exit /b 1
if exist "Binaries\Win64\UnrealEditor-ZombieGame.dll" (
    call "%BUILD%" ZombieGameEditor Win64 Development -Project="%PROJECT%" -WaitMutex
) else (
    rem Match UE's initial project build when the project browser is open.
    call "%BUILD%" ZombieGameEditor Win64 Development -Project="%PROJECT%" -WaitMutex -NoEngineChanges -NoHotReloadFromIDE
)
if errorlevel 1 exit /b 1
if not exist "%CD%\ZombieGame.code-workspace" (
    echo Workspace was not generated. Check the UnrealBuildTool output.
    exit /b 1
)
echo Build complete. Open ZombieGame.code-workspace in VS Code.
if /i "%~2"=="open" goto openEditor
exit /b 0

:openEditor
start "" "%ENGINE%\Engine\Binaries\Win64\UnrealEditor.exe" "%PROJECT%"
exit /b %errorlevel%

:missingTools
echo Install MSVC v143, VS 2022 Build Tools 17.14, Windows SDK 10.0.26100 and .NET Framework 4.8 SDK.
exit /b 2
