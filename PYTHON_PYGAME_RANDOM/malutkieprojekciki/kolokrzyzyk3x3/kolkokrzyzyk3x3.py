import funkcje as f

#variable

plansza = ['1', '2', '3',
           '4', '5', '6',
           '7', '8', '9']
row1 = [1, 2, 3]
row2 = [4, 5, 6]
row3 = [7, 8, 9]
wykorzystane = []
player = 1
gra = True


#logika gry

print("Witaj w grze kółko i krzyżyk!, zaczyna X!")
while gra:
    while True:
        print(row1)
        print(row2)
        print(row3)
        if plansza[0] == plansza[1] == plansza[2]:
            print(f"wygrywa {plansza[0].title()}!")
            break
        elif plansza[3] == plansza[4] == plansza[5]:
            print(f"wygrywa {plansza[3].title()}!")
            break
        elif plansza[6] == plansza[7] == plansza[8]:
            print(f"wygrywa {plansza[6].title()}!")
            break
        elif plansza[0] == plansza[3] == plansza[6]:
            print(f"wygrywa {plansza[0].title()}!")
            break
        elif plansza[1] == plansza[4] == plansza[7]:
            print(f"wygrywa {plansza[1].title()}!")
            break
        elif plansza[2] == plansza[5] == plansza[8]:
            print(f"wygrywa {plansza[2].title()}!")
            break
        elif plansza[0] == plansza[4] == plansza[8]:
            print(f"wygrywa {plansza[0].title()}!")
            break
        elif plansza[2] == plansza[4] == plansza[6]:
            print(f"wygrywa {plansza[2].title()}!")
            break
        elif len(wykorzystane) == 9:
            print("REMIS!")
            break
        else:
            player = player * -1
            while True:
                try:
                    pozycja = int(input("Wybierz pozycje: "))
                    if pozycja in wykorzystane:
                        print("Ta pozycja była juz wykorzystana!")
                    elif pozycja not in range(1, 10):
                        print("Wybierz dobra pozycje")
                    else:
                        f.make_ruch(player, pozycja, plansza, wykorzystane)
                        f.planszator(pozycja, player, row1, row2, row3)
                        break
                except ValueError:
                    print("Nieprawidlowa wartosc!")
    plansza = ['1', '2', '3',
               '4', '5', '6',
               '7', '8', '9']
    row1 = [1, 2, 3]
    row2 = [4, 5, 6]
    row3 = [7, 8, 9]
    wykorzystane.clear()
    player = 1                
    pytanie = input("Koniec! Chcesz zagrac jeszcze raz(tak/nie)?: ")
    if pytanie == 'tak':
        gra = True
    else:
        gra = False        