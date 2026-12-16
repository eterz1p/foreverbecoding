#gra wisielec bedzie bardzo trudna
haslo = ['d', 'z' ,'i', 'k', 'u', 's']
odpowiedzi = []
dobre_odpowiedzi = []
zycie = 0
gra = True
while gra:
    if zycie > 10 or sorted(haslo) == sorted(dobre_odpowiedzi):
        break
    litera = input(f"Podaj litere: (haslo ma {len(haslo)} liter)")
    litera = litera.lower()
    if litera.isalpha() == False:
        print("Nie mozesz podac cyfry")
    elif litera in odpowiedzi:
        print("juz podales taka litere, podaj inna")
    elif litera in dobre_odpowiedzi:
        print("Podales juz taka litere byla dobra")
    elif litera in haslo:
        dobre_odpowiedzi.append(litera)
        for numer, litera_haslo in enumerate(haslo):
            if litera == litera_haslo:
                print(f"Podales dobra litere {litera_haslo}, znajduje sie ona na {numer + 1} miejscu")
    else:
        print("Podałes zła litere")
        odpowiedzi.append(litera)
        zycie += 1
if zycie > 10:
    print("Skonczyly ci sie zycia")
else:
    print(f"Wygrałes, poprawne hasło to {''.join(haslo)}!")