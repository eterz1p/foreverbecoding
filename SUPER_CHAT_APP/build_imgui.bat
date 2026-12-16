set imgui_cpps=imgui_impl/imgui_demo.cpp ^
 imgui_impl/imgui_draw.cpp ^
 imgui_impl/imgui_impl_sdl3.cpp ^
 imgui_impl/imgui_impl_sdlrenderer3.cpp ^
 imgui_impl/imgui_tables.cpp ^
 imgui_impl/imgui_widgets.cpp ^
 imgui_impl/imgui.cpp

g++ -Wall -Wextra -g demo.cpp %imgui_cpps% -o app ^
 -I./ -Iinclude/ -Iinclude/imgui -L./ -lSDL3

