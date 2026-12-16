#pragma once
#include<iostream>
#include<typeinfo>
#define classname typeid(this).name()

class Engine;

class State
{
public:
  virtual ~State() {}

  void setEngine(Engine* engine) {
    _engine = engine;
  }

  virtual void DoWorkA() = 0;
  virtual void DoWorkB() = 0;

private:

protected:
  Engine* _engine;
};

class Engine 
{
public:
  Engine(State* state) : _state(nullptr) {
    TransitionTo(state);
  }

  ~Engine() { delete _state; }

  void TransitionTo(State* state) {
    if (_state) { delete _state; }
    _state = state;
    _state->setEngine(this);
  }

  void RequestA() { _state->DoWorkA(); }
  void RequestB() { _state->DoWorkB(); }

private:
  State* _state;

protected:
};

class ConcreteStateA : public State 
{
public:
  void DoWorkA() override {
    std::cout << classname << " Called DoWorkA()\n";
  }
  void DoWorkB() override {
    std::cout << classname << " Called DoWorkB()\n";
  }
private:
protected:
};

class ConcreteStateB : public State
{
public:
  void DoWorkA() override {
    std::cout << classname << " Called DoWorkA()\n";
    _engine->TransitionTo(new ConcreteStateA);
  }
  void DoWorkB() override {
    std::cout << classname << " Called DoWorkB()\n";
  }
private:
protected:
};

