wiadomosc = "Witaj użytkowniku, ten program wita cie jesli podasz swoje imie!"
wiadomosc += "\nPodaj swoje imie: "
name = input(wiadomosc.lstrip())
name = name.lower()
print(f"Witaj, {name}!")

