#zapisanie ulubionej liczby
from pathlib import Path
import json

path = Path('favourive_number.json')

favourite_number = input("Podaj swoją ulubioną liczbe: ")
contents = path.write_text(favourite_number)
json.dumps(contents)


