#zapisuje liczbe jesli podasz inna niz w pliku json
from pathlib import Path
import json

path = Path("ulubiona_liczba.json")

ulubiona_number = input("Podaj swoją ulubioną liczbe: ")

if ulubiona_number == path.read_text():
    print(f"Juz podałes {ulubiona_number}")
else:    
    contents = path.write_text(ulubiona_number)
    json.dumps(contents)
    print(f"{ulubiona_number} została zapisana")