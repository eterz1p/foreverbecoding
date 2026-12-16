from random import randint

class Dice:
    """object kostki"""
    def __init__(self, sides=6):
        self.sides = sides

    def roll_dice(self):
        rzut = randint(1, self.sides)
        print(f"Rzuciłeś kostą {self.sides} stronna i twoj wynik to {rzut}")

    def show_sides(self):
        print(f"kostka ma {self.sides} stron")




