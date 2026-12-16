print("Witaj w grze podaj wieksza liczbe! Gramy do 3")
gracz1score = 0
gracz2score = 0
gra = True
while gra:
    gracz1liczba = int(input("Gracz 1 podaj liczbe"))
    gracz2liczba = int(input("Gracz 2 podaj liczbe"))
    if gracz1liczba > gracz2liczba:
        gracz1score += 1
    elif gracz2liczba > gracz1liczba:
        gracz2score += 1
    else:
        gracz1score += 1
        gracz2score += 1
    print(f"Aktualny Wynik to Gracz1: {gracz1score} Gracz2: {gracz2score}!")
    if gracz1score == 3 or gracz2score == 3:
        gra = False
print("Koniec Gry!")
if gracz1score > gracz2score:
    print(f"Wygrywa gracz1")
elif gracz2score > gracz1score:
    print(f"Wygrywa gracz2")
else:
    print("REMIS")



