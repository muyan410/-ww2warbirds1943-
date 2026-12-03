@echo off
setlocal
rem Portable build: no absolute paths, no hard pause on CI.
rem GitHub Actions sets CI=true, so the final pause is skipped there.

echo [0a/3] Building ww2net.dll ...
gcc -O2 -shared -o ww2net.dll ww2net.c -lws2_32
if errorlevel 1 (echo Build FAILED: ww2net.dll & if not defined CI pause & exit /b 1)

echo [0b/3] Building ww2gfx.dll ...
gcc -O2 -shared -o ww2gfx.dll ww2gfx.c -lopengl32 -lgdi32 -luser32
if errorlevel 1 (echo Build FAILED: ww2gfx.dll & if not defined CI pause & exit /b 1)

echo [1/3] Syntax check...
gcc -fsyntax-only ww2.c -I. -finput-charset=UTF-8
if errorlevel 1 (echo Syntax check failed! & if not defined CI pause & exit /b 1)

echo [2/3] Resources...
windres app.rc -O coff -o app.res
if errorlevel 1 (echo Resource compile failed! & if not defined CI pause & exit /b 1)

echo [3/3] Building ww2.exe ...
gcc ww2.c app.res -O2 -I. -finput-charset=UTF-8 -fexec-charset=UTF-8 -o ww2.exe -Wl,--stack,16777216 third_party/bin/glew32.dll third_party/bin/glfw3.dll -lopengl32 -lws2_32 -lgdi32 -luser32 -lkernel32 -lwinmm -limm32 -static-libgcc
if errorlevel 1 (echo Build FAILED. & if not defined CI pause & exit /b 1)

echo Build OK.
if not defined CI pause
endlocal
