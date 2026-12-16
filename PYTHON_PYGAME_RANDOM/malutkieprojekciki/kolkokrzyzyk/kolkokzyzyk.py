# gra kolko i krzyzyk
#variable
a = """             
_1__|_2__
 3  | 4
"""
plansza = ['-', '-', '-', '-']
ruch_1 = True
ruch_2 = True
ruch_3 = True
ruch_4 = True
pozycja_1 = False
pozycja_2 = False
pozycja_3 = False
pozycja_4 = False
player1 = True
player2 = False
gra = True
print("Witaj w grze kółko i krzyżyk")
print(f"Oto plansza: {a}")
print("zaczyna X")
while gra:
    if plansza[0] == 'x' and plansza[1] == 'x':
        print("Wygrywa X!")
        break
    elif plansza[2] == 'x' and plansza[3] == 'x':
        print("Wygrywa X!")
        break
    elif plansza[0] =='x' and plansza [2] == 'x':
        print("Wygrywa X!")
        break
    elif plansza[1] == 'x' and plansza[3] == 'x':
        print("Wygrywa X!")
        break
    elif plansza[0] == 'o' and plansza[1] == 'o':
        print("Wygrywa O!")
        break
    elif plansza[2] == 'o' and plansza[3] == 'o':
        print("Wygrywa O!")
        break
    elif plansza[0] =='o' and plansza [2] == 'o':
        print("Wygrywa O!")
        break
    elif plansza[1] == 'o' and plansza[3] == 'o':
        print("Wygrywa O!")
        break
    elif plansza == ['o', 'x', 'x', 'o'] or plansza == ['x', 'o', 'o', 'x']:
        print("Remis!")
        break
    else:
        while True: #to wybieracz pozycji
            pozycja = input("wybierz pozycje 1,2,3 lub 4: ")
            if pozycja == '1' and ruch_1 == True:
                pozycja_1 = True
                ruch_1 = False
                break
            elif pozycja == '2' and ruch_2 == True:
                pozycja_2 = True
                ruch_2 = False
                break
            elif pozycja == '3' and ruch_3 == True:
                pozycja_3 = True
                ruch_3 = False
                break
            elif pozycja == '4' and ruch_4 == True:
                pozycja_4 = True
                ruch_4 = False
                break
            else:
                print("nie wybrales pozycji lub wybrales ta sama")
                print(plansza)
        while pozycja_1 == True:
            if player1 == True:
                plansza.pop(0)
                plansza.insert(0, 'x')
                player1 = False
                player2 = True
                pozycja_1 = False
                print("Kolejny!")
                break
            elif player2 == True:
                plansza.pop(0)
                plansza.insert(0, 'o')
                player1 = True
                player2 = False
                pozycja_1 = False
                print("Kolejny!")
                break
        while pozycja_2 == True:
            if player1 == True:
                plansza.pop(1)
                plansza.insert(1, 'x')
                player1 = False
                player2 = True
                pozycja_2 = False
                print("Kolejny!")
                break
            elif player2 == True:
                plansza.pop(1)
                plansza.insert(1, 'o')
                player1 = True
                player2 = False
                pozycja_2 = False
                print("Kolejny!")
                break
        while pozycja_3 == True:
            if player1 == True:
                plansza.pop(2)
                plansza.insert(2, 'x')
                player1 = False
                player2 = True
                pozycja_3 = False
                print("Kolejny!")
                break
            elif player2 == True:
                plansza.pop(2)
                plansza.insert(2, 'o')
                player1 = True
                player2 = False
                pozycja_3 = False
                print("Kolejny!")
                break
        while pozycja_4 == True:
            if player1 == True:
                plansza.pop(3)
                plansza.insert(3, 'x')
                player1 = False
                player2 = True
                pozycja_4 = False
                print("Kolejny!")
                break
            elif player2 == True:
                plansza.pop(3)
                plansza.insert(3, 'o')
                player1 = True
                player2 = False
                pozycja_4 = False
                print("Kolejny!")
                break
print("Koniec Gry!")
x = input("Chcesz zagrac jeszcze raz? tak/nie")
if x == 'tak':
    plansza = ['-', '-', '-', '-']
    gra = True
else:
    print("Dzieki za gre")

