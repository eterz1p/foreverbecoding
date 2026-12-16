grid = [
    [0, 0, 0, 4],
    [0, 0, 0, 0],
    [2, 0, 0, 3],
    [4, 0, 1, 2]
]



def check_square(grid, x, y, i=3):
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

print(check_square(grid, 2, 2))