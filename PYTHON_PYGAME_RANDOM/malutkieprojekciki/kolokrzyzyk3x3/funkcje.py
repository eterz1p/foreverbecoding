def make_ruch(player, pozycja, plansza, wykorzystane):
    """Funkcja do ruchu w grze kolko i krzyzyk 3x3"""
    if player == -1:
        plansza.pop(pozycja-1)
        plansza.insert(pozycja-1, 'x')
        wykorzystane.append(pozycja)
    elif player == 1:
        plansza.pop(pozycja-1)
        plansza.insert(pozycja-1, 'o')
        wykorzystane.append(pozycja)
    return plansza

def planszator(pozycja, player, row1, row2, row3):
    """Funkcja do rysowania planszy"""
    if pozycja == 4 and player == -1:
        row2.pop(0)
        row2.insert(0, 'x')
    elif pozycja == 4 and player == 1:
        row2.pop(0)
        row2.insert(0, 'o')
    elif pozycja == 5 and player == -1:
        row2.pop(1)
        row2.insert(1, 'x')
    elif pozycja == 5 and player == 1:
        row2.pop(1)
        row2.insert(1, 'o')
    elif pozycja == 6 and player == -1:
        row2.pop(2)
        row2.insert(2, 'x')
    elif pozycja == 6 and player == 1:
        row2.pop(2)
        row2.insert(2, 'o')
    elif pozycja == 7 and player == -1:
        row3.pop(0)
        row3.insert(0, 'x')
    elif pozycja == 7 and player == 1:
        row3.pop(0)
        row3.insert(0, 'o')
    elif pozycja == 8 and player == -1:
        row3.pop(1)
        row3.insert(1, 'x')
    elif pozycja == 8 and player == 1:
        row3.pop(1)
        row3.insert(1, 'o')
    elif pozycja == 9 and player == -1:
        row3.pop(2)
        row3.insert(2, 'x')
    elif pozycja == 9 and player == 1:
        row3.pop(2)
        row3.insert(2, 'o')
    elif pozycja == 1 and player == -1:
        row1.pop(0)
        row1.insert(0, 'x')
    elif pozycja == 1 and player == 1:
        row1.pop(0)
        row1.insert(0, 'o')
    elif pozycja == 2 and player == -1:
        row1.pop(1)
        row1.insert(1, 'x')
    elif pozycja == 2 and player == 1:
        row1.pop(1)
        row1.insert(1, 'o')
    elif pozycja == 3 and player == -1:
        row1.pop(2)
        row1.insert(2, 'x')
    elif pozycja == 3 and player == 1:
        row1.pop(2)
        row1.insert(2, 'o')
        return row1, row2, row3