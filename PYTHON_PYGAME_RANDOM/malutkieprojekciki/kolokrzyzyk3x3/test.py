
plansza = ['1', '2', '3', '4', '5', '6', '7', '8', '9']

def planszator():
    """Funkcja do rysowania planszy"""
    print(f"{plansza[0]} | {plansza[1]} | {plansza[2]}")
    print("--+---+--")
    print(f"{plansza[3]} | {plansza[4]} | {plansza[5]}")
    print("--+---+--")
    print(f"{plansza[6]} | {plansza[7]} | {plansza[8]}") 

def check_winner():
    """Sprawdza, czy jest zwycięzca"""
    zwycieskie_kombinacje = [(0, 1, 2), (3, 4, 5), (6, 7, 8), 
                             (0, 3, 6), (1, 4, 7), (2, 5, 8), 
                             (0, 4, 8), (2, 4, 6)]
    for a, b, c in zwycieskie_kombinacje:
        if plansza[a] == plansza[b] == plansza[c]:
            return plansza[a]
    return None

planszator()
winner = check_winner()
if winner:
    print("winner")




costam = [(0, 1), (3, 4), (6, 7)]
for a, b in costam:
    if sum([a, b]) == 1:
        print("jest taka wartosc")
    else:
        break