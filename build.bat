@echo off
rem Command-line build (needs Visual Studio 2022). The first run downloads and builds SDL2 (1-2 minutes).
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1
cmake --preset debug || exit /b 1
cmake --build --preset debug || exit /b 1
echo.
echo Done: build\debug\chip8.exe ^<rom file^>
