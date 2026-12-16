@echo off
if "%~1"=="" (
    echo Choose your platform. Options available: '$build sdl' '$build glfw'
    exit /b 1
)

echo [MSVC COMPILER BUILD]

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

    cl /c /Zi src/gl.c /Fobuild\gl.obj /I./include
    cl /c /Zi /W4 /Fobuild\eter.obj src/glfw_platform.cpp /I./include
    link build\gl.obj build\eter.obj /OUT:build\hej.exe /DEBUG /SUBSYSTEM:CONSOLE pak_glfw\glfw3dll.lib opengl32.lib

    @echo off
) else if /i "%platform%"=="sdl" (
    @echo on
    copy pak_sdl\SDL3.dll build\

    cl /c /Zi src/gl.c /Fobuild\gl.obj /I./include
    cl /c /Zi /W4 /Fobuild\eter.obj src\sdl_platform.cpp /I./include
    link build\gl.obj build\eter.obj /OUT:build\hej.exe /DEBUG /SUBSYSTEM:CONSOLE pak_sdl\SDL3.lib opengl32.lib

    @echo off
)

move vc140.pdb build\
copy resources\etersheet.png build\
copy shaders\default.vs build\
copy shaders\default.fs build\
copy shaders\chunk.vs build\
copy shaders\chunk.fs build\
copy shaders\screen.vs build\
copy shaders\screen.fs build\
copy shaders\debug.vs build\
copy shaders\debug.fs build\
copy shaders\text.vs build\
copy shaders\text.fs build\
copy shaders\2d.vs build\
copy shaders\2d.fs build\
