import random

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




def grid_display (grid):
    """Funkcja do wyswietlania grida"""
    for row in grid:
        for num in row:
            print(num, end=' ')
        print()

grid_display(grid)
        