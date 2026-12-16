:: Build_n_run windows edition.
:: -mwindows (this flag hides console when built)
g++ -Wall -Wextra -g main.cpp -o app -I./ -Iinclude/ -L./ -lSDL3 -lSDL3_ttf -lenet64 -lws2_32 -lwinmm
