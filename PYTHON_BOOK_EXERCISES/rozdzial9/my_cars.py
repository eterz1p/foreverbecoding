import car

bmw = car.Cars("BMW", "x8", "2016")
bmw.get_descriptive_name()
tesla = car.ElectricCar("Tesla", "Model S", "2020")
tesla.get_descriptive_name()
tesla.battery.get_battery_size()