#include <iostream>
#include"Observer.h"
#include"Subject.h"
#include"State.h"
int main()
{
  //Observer obs;  // ekran w moim przypadku!
  //Subject sub; //  plansza chinczyka!

  //sub.addObserver(&obs);
  //for (int i = 0; i < 10; ++i) {
  //  sub.notify();
  //}

  Engine engine1(new ConcreteStateB);

  return 0;
}