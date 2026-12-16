from pathlib import Path
import json

inpute = input("Wpisz swoja nazwe uzytkownika: ")
path = Path(f'{inpute}.json')

if path.exists():
    contents = path.read_text()
    username = json.loads(contents)
    print(f"Welcome back {username}")
else:
    zawartosc = json.dumps(inpute)
    path.write_text(zawartosc)
    print(f"Powinnismy ciebie zapamietac {inpute}")


