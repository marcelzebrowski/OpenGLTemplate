@echo off
setlocal EnableExtensions DisableDelayedExpansion

pushd "%~dp0" || exit /b 1

if not exist "CMakeLists.txt" (
    echo Fehler: CMakeLists.txt fehlt neben diesem Skript. 1>&2
    goto :failed
)

where cmake.exe >nul 2>&1 || (
    echo Fehler: cmake.exe wurde nicht gefunden. 1>&2
    goto :failed
)

if exist "build\" (
    echo Loesche den bisherigen build-Ordner ...
    rmdir /s /q "build" || goto :failed
)

call :build Debug || goto :failed
call :build Release || goto :failed

echo Debug und Release wurden erfolgreich gebaut.
popd
exit /b 0

:build
echo.
echo === %~1 ===
cmake -S . -B "build\%~1" -DCMAKE_BUILD_TYPE=%~1 || exit /b 1
cmake --build "build\%~1" --config %~1 --parallel
exit /b %errorlevel%

:failed
echo Neuaufbau abgebrochen. 1>&2
popd
exit /b 1