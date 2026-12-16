"""Class representing a car"""

class Cars:
    """A simple attempt to represent a car"""
    def __init__(self, make, model, year):
        """Car atributes"""
        self.make = make
        self.model = model
        self.year = year
        self.licznik = 0
        self.gas_tank = 0

    def fill_gas_tank(self, value):
        self.gas_tank += value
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
        print(f"{long_name}")
        return long_name
    
    def read_licznik(self):
        """pokazuje licznik samochodu"""
        print(f"Ten samochod ma {self.licznik} na liczniku")
