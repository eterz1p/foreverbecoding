#pragma once
#include<vector>
#include<iostream>

class Observer; // forward declaration

// Jest interesuj¹cy jest obserwowany // plansza
class Subject
{
public:
  void addObserver(Observer* observer);
  void notify();
private:
  std::vector<Observer*> observers;

protected:

};

