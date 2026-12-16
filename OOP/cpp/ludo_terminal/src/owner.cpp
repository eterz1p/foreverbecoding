#include"owner.h"

void Owner::setColor(int owner_id) {
  switch (owner_id) {
  case 0:
    color = "blue";
    break;
  case 1:
    color = "red";
    break;
  case 2:
    color = "green";
    break;
  case 3:
    color = "yellow";
    break;
  default:
    color = "unknown";
    break;
  }
}