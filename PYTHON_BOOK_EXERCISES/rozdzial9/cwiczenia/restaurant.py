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