from car import Cars

class Battery:
    """classa baterii"""
    def __init__(self, battery_size=40):
        self.battery_size = battery_size

    def get_battery_size(self):
        print(f"Pojemnosc baterii to: {self.battery_size}")

    def get_range(self):
        if self.battery_size == 40:
            range = 150
        elif self.battery_size == 60:
            range = 200
        print(f"Ten samochod przejedzie {range}km") 
    
    def upgrade_battery(self):
        """ulepsza baterie w aucie"""
        self.battery_size = 60


class ElectricCar(Cars):
    """Elektryczny samochod klasa z klasy"""
    def __init__(self, make, model, year):
        super().__init__(make, model, year)
        self.battery = Battery()
        self.akumulator = 0

    def get_naladowanie(self):
        """pokazuje stan akumulatora"""
        print(f"{self.make} ma {self.akumulator} naladowania")
    
    def fill_gas_tank(self):
        print("Nie mozna wlac paliwa do elektrycznego samochodu")