#include"Subject.h"
#include"Observer.h"

void Subject::addObserver(Observer* observer) {
  observers.push_back(observer);
};

void Subject::notify() {
  for (auto& obs : observers) {
    obs->onNotify();
  }
};