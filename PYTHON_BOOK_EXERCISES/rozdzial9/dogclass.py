class Dog:
    """A simple attempt to model a dog :D"""

    def __init__(self, name, age):
        """Name and age atributes"""
        self.name = name
        self.age = age
    
    def sit(self):
        """Symuluje siadanie psa"""
        print(f"{self.name} is now sitting.")
    
    def roll_over(self):
        """Symuluje rolowanie psa"""
        print(f"{self.name} did a barrel roll.")

my_dog = Dog("kokos", 12)

print(f"Moj pies ma na imie {my_dog.name.title()}.")
print(f"Moj pies ma {my_dog.age} lat.")

my_dog.sit()
my_dog.roll_over()

pies = Dog("Klara", 6)

print(f"Siema {pies.name}")
print(f"{pies.name} ma {pies.age} lat")

pies.sit()
pies.roll_over()        