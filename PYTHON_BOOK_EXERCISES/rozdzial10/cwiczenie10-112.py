#odczytuje ulubiona liczbe!
from pathlib import Path
import json

path = Path('favourive_number.json')
favourite_number = path.read_text()
liczba = json.loads(favourite_number)

print(f"Your favourtie number is {liczba}")