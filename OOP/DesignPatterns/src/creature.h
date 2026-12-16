#pragma once
class Creature {
public:
  virtual ~Creature() {};
  int     getHp() { return HitPoints; }
  int     getSpeed() { return Speed; }
  int     getAttack() { return Attack; }
protected:
  int HitPoints = 0;
  int Speed = 0;
  int Attack = 0;
};

class Dog : public Creature {
public:
  Dog() { HitPoints = 3; Speed = 3; Attack = 3; }
  void Bark() {};
};
class Cat : public Creature {
public:
  Cat() { HitPoints = 2; Speed = 2; Attack = 2; }
  void Meow() {};
};
class Mouse : public Creature {
public:
  Mouse() { HitPoints = 1; Speed = 1; Attack = 1; }
  void Squeak() {};
};