@echo off
call "%~dp0pc_env.bat" || exit /b 1
rem lp2-nx: portable toolchain folder LP2_TOOLCHAIN (tools\lp2_env.bat)
cmake --build "%~dp0..\out\host" --target %1 -j %FILA_JOBS%
