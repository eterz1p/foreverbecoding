from pathlib import Path

pliki = ["cats.txt", "dogs.txt"]

for plik in pliki:
    path = Path(plik)
    try:
        print(path.read_text())
    except FileNotFoundError:
        pass





