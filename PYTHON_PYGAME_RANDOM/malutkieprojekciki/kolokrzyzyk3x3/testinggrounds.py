row1 = [1, 2, 3]
row2 = [4, 5, 7]
row3 = [7, 8, 9]

rowsy = 1
cos = 'x'
player1 = -1
pozycja = 4



def planszator(pozycja):
    if pozycja == 4 and player1 == -1:
        pozycja = 0
        row2.pop(0)
        row2.insert(0, 'x')

planszator(pozycja)

print(row2)
