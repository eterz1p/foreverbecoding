class Cars:
    num_of_cars = 0
    """A simple attempt to represent a car"""
    def __init__(self, make, model, year):
        """Car atributes"""
        self.make = make
        self.model = model
        self.year = year
        self.licznik = 0
        self.gas_tank = 0
        Cars.num_of_cars += 1

    def fill_gas_tank(self):
        self.gas_tank += 1
        print(self.gas_tank)

    def update_licznik(self, kilometry):
        """updejtuje licznik"""
        if self.licznik <= kilometry:
            self.licznik = kilometry
        else:
            print("U cant roll back wariat")

    def dodawanie_licznik(self, dodaj):
        """dodaje po ile wpiszesz"""
        if dodaj <= 0:
            print("Co probujesz zrobic?")
        else:
            self.licznik += dodaj

    def get_descriptive_name(self):
        """Printuje wszystkie szczegoly"""
        long_name = f"{self.make} {self.model} {self.year}"
        return long_name
    
    def read_licznik(self):
        """pokazuje licznik samochodu"""
        print(f"Ten samochod ma {self.licznik} na liczniku")
    
seat = Cars("seat", "ibiza", "2006")
print(seat.get_descriptive_name())
seat.fill_gas_tank()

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
        print(self.gas_tank)



tesla = ElectricCar("tesla", "s", "2021")
print(tesla.get_descriptive_name())
tesla.get_naladowanie()
tesla.battery.get_battery_size()
tesla.battery.get_range()
tesla.battery.upgrade_battery()
tesla.battery.get_battery_size()
tesla.battery.get_range()

print(Cars.num_of_cars)

