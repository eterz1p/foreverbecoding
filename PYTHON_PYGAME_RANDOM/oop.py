class Monster:
    def __init__(self, health, energy):
        self.health = health
        self.energy = energy

    def get_damage(self, amount):
        self.health -= amount
        print(self.health)

class Hero:
    def __init__(self, damage, monster):
        self.damage = damage
        self.monster = monster

    def attack_monster(self):
        self.monster.get_damage(self.damage)

monster = Monster(100, 50)

heros = Hero(10, monster)
heros.attack_monster()











