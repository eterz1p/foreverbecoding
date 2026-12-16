:: -mwindows (this flag hides console when built)

:: if "%1"=="foo"Equal
:: if not "%1"=="foo"Not equal
:: if /i "%1"=="foo"Case-insensitive equal
:: if "%var%"==""Check if variable is empty

:: set myBool=1
:: if "%myBool%"=="1" (
::     echo True
:: ) else (
::     echo False
:: )

:: LUDZIE TO DLA CIEBIE SLUPKI W STATYSTYKACH!

@echo off
if "%~1"=="" (
    echo Choose your platform. Options available: '$build sdl' '$build glfw'
    exit /b 1
)

echo [GCC COMPILER BUILD]

set platform=

if /i "%~1"=="sdl" (
    echo [Platform SDL selected]
    set platform=sdl
) else if /i "%~1"=="glfw" (
    echo [Platform GLFW selected]
    set platform=glfw
) else (
    echo No such platform supported!
    echo Options available: '$build sdl' '$build glfw'
    exit /b 1
)

if exist build rmdir /s /q build
mkdir build

if /i "%platform%"=="glfw" (
    @echo on
    copy pak_glfw\glfw3.dll build\

    gcc -c -g src/gl.c -o build/gl.o -I./include
    g++ -c -g -Wall -Wextra -o build/eter.o -g src/glfw_platform.cpp -I./include
    g++ build/gl.o build/eter.o -o build/hej -L./pak_glfw -lglfw3 -lopengl32

    @echo off
) else if /i "%platform%"=="sdl" (
    @echo on
    copy pak_sdl\SDL3.dll build\

    gcc -c -g src/gl.c -o build/gl.o -I./include
    g++ -c -g -Wall -Wextra -o build/eter.o -g src/sdl_platform.cpp -I./include
    g++ build/gl.o build/eter.o -o build/hej -L./pak_sdl -lSDL3 -lopengl32

    @echo off
)