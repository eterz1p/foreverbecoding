wiadomosc = "Sprawdz czy podana liczba jest wielokrotoscia liczby 10 :)"
wiadomosc += "\nPodaj liczbe: "
liczba = input(wiadomosc)
liczba = int(liczba)
if liczba % 10 == 0:
    print(f"Liczba {liczba} to wielokrotnosc liczby 10")
else:
    print(f"Liczba {liczba} to nie jest wielokrotnosc liczby 10")