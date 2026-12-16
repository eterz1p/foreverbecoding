class Restaurant:
    """Class restauracji"""
    def __init__(self,restaurant_name,cuisine_type):
        """Name and cuisine type"""
        self.restaurant_name = restaurant_name
        self.cuisine_type = cuisine_type
        self.number_served = 0

    def desctirbe_restaurant(self):
        """Informacje o restauracji"""
        print(f"Ta restauracja nosi nazwe {self.restaurant_name}")
        print(f"Typ kuchni to: {self.cuisine_type}")
        print(f"Liczba obsluzonych klientow to: {self.number_served}")

    def open_restaurant(self):
        """Informacja o otwarciu restauracji"""
        print(f"{self.restaurant_name} jest juz otwarta")

    def set_number_served(self, number):
        """ustawia liczbe obsluzonych klientów"""
        self.number_served = number

    def  increment_number_served(self, number):
        """dodaje do liczby klientow"""
        self.number_served += number

mc_donald = Restaurant("McDonald", "Fast-food")
cma = Restaurant("Cma", "Domowe obiady")
goracy_trojkat = Restaurant("Goracy Trojkat", "Pizza")

mc_donald.number_served = 10
cma.number_served = 5
goracy_trojkat.number_served = 20

mc_donald.desctirbe_restaurant()
mc_donald.open_restaurant()

cma.desctirbe_restaurant()
cma.open_restaurant()

goracy_trojkat.desctirbe_restaurant()
goracy_trojkat.open_restaurant()

mc_donald.set_number_served(60600)
mc_donald.desctirbe_restaurant()

mc_donald.increment_number_served(1)
mc_donald.desctirbe_restaurant()

class IceCreamStand(Restaurant):
    """child classa symulujaca icecream stand"""
    def __init__(self, restaurant_name, cuisine_type):
        super().__init__(restaurant_name, cuisine_type)
        self.flavours = ["chocolate", "banana", "pistacje"]

    def get_flavours(self):
        """metoda na wyswietlanie smakow w budce z lodami"""
        for flavour in self.flavours:
            print(flavour)

cymes = IceCreamStand("Cymes", "Lody")
cymes.get_flavours()



        