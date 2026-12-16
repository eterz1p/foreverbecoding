grid = [
    [0, 0, 1, 1],
    [0, 0, 1, 1],
    [2, 2, 3, 3],
    [2, 2, 3, 3]
]


grid_dwa = [
    [0, 0, 0, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0]
]

for x in range(len(grid)):
    for y in range(len(grid[x])):
        if x == 0 and y in range(0,2):
            grid_dwa[x][y] = grid[x][y]
        if x == 0 and y in range(2,4):
            grid_dwa[x+1][y] = grid[x][y]
        if x == 1 and y in range(0,2):
            grid_dwa[x-1][y+2] = grid[x][y]
        if x == 1 and y in range(2,4):
            grid_dwa[x][y-2] = grid[x][y]
        if x == 2 and y in range(0,2):
            grid_dwa[x][y] = grid[x][y]
        if x == 2 and y in range(2,4):
            grid_dwa[x+1][y] = grid[x][y]
        if x == 3 and y in range(0,2):
            grid_dwa[x-1][y+2] = grid[x][y]
        if x == 3 and y in range(2,4):
            grid_dwa[x][y-2] = grid[x][y]

for row in grid_dwa:
    print(row)




   
                








