#include"ludo_display.h"
#include<array>

const std::array<std::array<char, 11>, 11> LudoBoard::Display::display_template{ {
    {'r', 'r', 'r', 'r', 'T', 'T', 'T', 'g', 'g', 'g', 'g'},
    {'r', '1', '1', 'r', 'T', 'x', 'T', 'g', '2', '2', 'g'},
    {'r', '1', '1', 'r', 'T', 'x', 'T', 'g', '2', '2', 'g'},
    {'r', 'r', 'r', 'r', 'T', 'x', 'T', 'g', 'g', 'g', 'g'},
    {'T', 'T', 'T', 'T', 'T', 'x', 'T', 'T', 'T', 'T', 'T'},
    {'T', 'x', 'x', 'x', 'x', 'F', 'x', 'x', 'x', 'x', 'T'},
    {'T', 'T', 'T', 'T', 'T', 'x', 'T', 'T', 'T', 'T', 'T'},
    {'b', 'b', 'b', 'b', 'T', 'x', 'T', 'y', 'y', 'y', 'y'},
    {'b', '0', '0', 'b', 'T', 'x', 'T', 'y', '3', '3', 'y'},
    {'b', '0', '0', 'b', 'T', 'x', 'T', 'y', '3', '3', 'y'},
    {'b', 'b', 'b', 'b', 'T', 'T', 'T', 'y', 'y', 'y', 'y'}
} };

void LudoBoard::Display::draw()
{
}
