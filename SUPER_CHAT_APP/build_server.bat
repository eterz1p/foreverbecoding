:: Build_n_run windows edition.
:: -mwindows (this flag hides console when built)
g++ -Wall -Wextra -g server.cpp -o server -I./ -Iinclude/ -L./ -lenet64 -lws2_32 -lwinmm

