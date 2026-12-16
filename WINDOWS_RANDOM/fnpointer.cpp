#include <stdio.h>
#include <stdlib.h>

//https://blog.devgenius.io/crafting-oop-magic-in-c-using-tagged-unions-61c155dcf349
//https://blog.devgenius.io/crafting-object-like-magic-in-c-d8342a9213c6

struct Shape {
  void (*display)(void *);
};

struct Circle {
  struct Shape base;
  int radius;
};

struct Square {
  struct Shape base;
  int sideLength;
};

// Method implementation for the base class
void shapeDisplay(void* obj) {
    printf("Displaying a shape.\n");
}

// Method implementation for the Circle class
void circleDisplay(void* obj) {
    Circle* circle = (Circle*)obj;
    printf("Displaying a circle with radius %d.\n", circle->radius);
}

// Method implementation for the Square class
void squareDisplay(void* obj) {
    Square* square = (Square*)obj;
    printf("Displaying a square with side length %d.\n", square->sideLength);
}

struct Circle *createCircle(int radius) {
  struct Circle *circle = (struct Circle *)malloc(sizeof(struct Circle));
  circle->base.display = &circleDisplay;
  circle->radius = radius;
  return circle;
}
struct Square *createSquare(int sideLength) {
  struct Square *square = (struct Square *)malloc(sizeof(struct Square));
  square->base.display = &squareDisplay;
  square->sideLength = sideLength;
  return square;
}

int main() {
  // Creating instances of Circle and Square using createCircle and createSquare functions

  struct Shape *circle1 = (struct Shape *)createCircle(10);
  struct Shape *circle2 = (struct Shape *)createCircle(20);
  struct Shape *square1 = (struct Shape *)createSquare(50);
  struct Shape *square2 = (struct Shape *)createSquare(45);

  // Displaying the shapes using polymorphism

  circle1->display(circle1);
  circle2->display(circle2);
  square1->display(square1);
  square2->display(square2);

  // Freeing allocated memory

  free(circle1);
  free(circle2);
  free(square1);
  free(square2);

  return 0;
}