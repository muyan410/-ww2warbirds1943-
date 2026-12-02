@echo off
echo [0a/3] Building ww2net.dll ...
gcc -O2 -shared -o ww2net.dll "D:\Desktop\软件开发\fly-ww2\src\ww2net.c" -lws2_32
echo [0b/3] Building ww2gfx.dll ...
gcc -O2 -shared -o ww2gfx.dll "D:\Desktop\软件开发\fly-ww2\src\ww2gfx.c" -lopengl32 -lgdi32 -luser32

echo [1/3] Syntax check...
gcc -fsyntax-only "D:\Desktop\软件开发\fly-ww2\src\ww2.c" -I"D:\glew-2.3.1\include" -finput-charset=UTF-8
if %errorlevel% neq 0 ( echo Syntax check failed! & pause & exit /b %errorlevel% )

echo [2/3] Resources...
windres app.rc -O coff -o app.res

echo [3/3] Building ww2.exe ...
gcc "D:\Desktop\软件开发\fly-ww2\src\ww2.c" app.res -O2 -I"D:\glew-2.3.1\include" -finput-charset=UTF-8 -fexec-charset=UTF-8 -o ww2.exe -Wl,--stack,16777216 "D:\glew-2.3.1\bin\Release\x64\glew32.dll" -L"D:\glfw-3.5.1.bin.WIN64\lib-mingw-w64" -lglfw3 -lopengl32 -lws2_32 -lgdi32 -luser32 -lkernel32 -lwinmm -limm32 -static-libgcc

if %errorlevel% equ 0 ( echo Build OK. ) else ( echo Build FAILED. )
pause