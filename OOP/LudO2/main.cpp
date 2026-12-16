#include"Display.h"
#include"Board.h"
#include"Player.h"
#include"enums.h"
#include"InputHandler.h"
int main()
{
  InputHandler input;

  Player p{Game::Number::ONE, Game::Color::BLUE};
  Display d;
  Board x;

  d.render(x, p);

  return 0;
}
