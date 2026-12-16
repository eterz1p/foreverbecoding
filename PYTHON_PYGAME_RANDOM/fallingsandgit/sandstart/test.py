board = [[1, 2, 3],
         [4, 5, 6],
         [7, 8, 9]]

for row in range(len(board)- 1, -1, -1):
    for col in range(len(board[row])- 1, -1, -1):
        print(row, col)


golgota = {(4, 4): 'cos', (4, 5): 'rotek'}

xd = sorted(golgota.items(), reverse=True)

print(xd)