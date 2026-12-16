from pathlib import Path

imie = input("Podaj swoje imie: ")
wiadomosc = f"Zapraszam Cię na impreze {imie.title().strip()}"

path = Path("guest.txt")
path.write_text(wiadomosc)
