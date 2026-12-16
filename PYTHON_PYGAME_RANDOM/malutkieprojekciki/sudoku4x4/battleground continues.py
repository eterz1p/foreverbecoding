
grid = [
    [0, 0, 0, 4],
    [0, 0, 0, 0],
    [2, 0, 0, 3],
    [4, 0, 1, 2]
]

def find_pos(grid, value=0):
    for x in range(len(grid)):  # Loop through rows
        for y in range(len(grid[x])):  # Loop through columns in each row
            if grid[x][y] == value:  # If the cell matches the value
                return (x, y)  # Return the position (row, column)
    return None  # Return None if no empty cell is found

# Test the function
print(find_pos(grid))




def check_row(grid, x):
    """Funkcja do sprawdzania linii poziomej"""
    for i in range(1,5):
        if i not in grid[x]:
            return i
        


def check_column(grid, y, i):
    """Funkcja do sprawdzania linii pionowej"""
    grid_temp = [
    [0, 0, 0, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0]
    ]
    for a in range(len(grid)):
        for b in range(len(grid[a])):
            grid_temp[b][a] = grid[a][b]  #przemienia rzedy z kolumnami
    if i not in grid_temp[y]:
        return i
    
def check_square(grid, x, y, i=1):
    """Funkcja do sprawdzenia kwadratu"""
    grid_temp = [
    [0, 0, 0, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0],
    [0, 0, 0, 0]
    ]
    for a in range(len(grid)):      #przemienia grida na squery zeby sprawdzic czy pasuje liczba
        for b in range(len(grid[a])):
            if a == 0 and b in range(0,2):
                grid_temp[a][b] = grid[a][b]
            if a == 0 and b in range(2,4):
                grid_temp[a+1][b] = grid[a][b]
            if a == 1 and b in range(0,2):
                grid_temp[a-1][b+2] = grid[a][b]
            if a == 1 and b in range(2,4):
                grid_temp[a][b-2] = grid[a][b]
            if a == 2 and b in range(0,2):
                grid_temp[a][b] = grid[a][b]
            if a == 2 and b in range(2,4):
                grid_temp[a+1][b] = grid[a][b]
            if a == 3 and b in range(0,2):
                grid_temp[a-1][b+2] = grid[a][b]
            if a == 3 and b in range(2,4):
                grid_temp[a][b-2] = grid[a][b]

    if grid[x][y] == grid[0][0] or grid[0][1] or grid[1][0] or grid[1][1]:
        if i not in grid_temp[0]:
            return i
    elif grid[x][y] == grid[0][2] or grid[0][3] or grid[1][2] or grid[1][3]:
        if i not in grid_temp[1]:
            return i
    elif grid[x][y] == grid[2][0] or grid[2][1] or grid[3][0] or grid[3][1]:
        if i not in grid_temp[2]:
            return i
    elif grid[x][y] == grid[2][2] or grid[2][3] or grid[3][2] or grid[3][3]:
        if i not in grid_temp[3]:
            return i
        



print(check_square(grid, 1, 2))


def check_square(grid, x, y, i=1):
    """Check if number 'i' can be placed in the 2x2 square containing (x, y)"""
    # Determine the top-left corner of the 2x2 square based on (x, y)
    start_x = (x // 2) * 2
    start_y = (y // 2) * 2

    # Extract the 2x2 square from the grid
    square = [
        grid[start_x][start_y], grid[start_x][start_y + 1],
        grid[start_x + 1][start_y], grid[start_x + 1][start_y + 1]
    ]

    # Check if 'i' is not already in the 2x2 square
    if i not in square:
        return i
    return None





    
    
    








        


            





















