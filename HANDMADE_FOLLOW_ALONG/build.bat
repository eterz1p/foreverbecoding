:: Build_n_run windows edition.
@ECHO OFF

set app_name=app.exe
set cl_flags=/Zi /W4 /wd4146 /wd4245 /MT /D_CRT_SECURE_NO_WARNINGS
set libs=User32.lib Gdi32.lib Shell32.lib legacy_stdio_definitions.lib

IF NOT EXIST "build" MKDIR "build"

:: saves your current directory and changes to a new one
pushd "build" 

cl %cl_flags% ..\win32_app.c ..\eter_input.c ..\win32_debug_console.c %libs% /Fe:%app_name%

:: if no errors run the app.
IF %ERRORLEVEL%==0 %app_name%

:: returns you to the saved directory.
popd
