#pragma once
#include"creature.h"

class Spawner {
public:
  virtual ~Spawner() {};
  virtual Creature* spawn() = 0;
};

class DogSpawner : Spawner {
public:
  Creature* spawn() { return new Dog(); }
};
class CatSpawner : Spawner {
public:
  Creature* spawn() { return new Cat(); }
};
class MouseSpawner : Spawner {
public:
  Creature* spawn() { return new Mouse(); }
};