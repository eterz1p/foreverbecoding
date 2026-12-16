#include <stdio.h>

#define CAR 1
#define BOAT 2

struct common {
  int type;  // common initial sequence
};

struct car {
  int type; // common initial sequence 

  int mileage;
};

struct boat {
  int type;  // common initial sequence

  int mileage;
  float buoyancy; 
};

union vehicle {
  struct common common;
  struct car car;
  struct boat boat;
};


void print_vehicle(union vehicle v)
{
   switch (v.common.type)
   {
      case CAR:
        printf("Car milage is: %d", v.car.mileage);
        break;
      case BOAT:
        printf("Boat milage is: %d, buoyancy: %f\a", v.boat.mileage, v.boat.buoyancy);
        break;
      default:
        break;
   }
}

int main(void)
{
  union vehicle vehicle;

  struct car car;
  car.type = CAR;
  car.mileage = 20;

  struct boat boat;
  boat.type = BOAT;
  boat.buoyancy = 9810.0f;
  boat.mileage = 50;
  
  vehicle.car = car;

  print_vehicle(vehicle);
    
  vehicle.boat = boat;
  

  print_vehicle(vehicle);
  return 0;
}
