grid = [
    [1, 2, 3],
    [4, 5, 6],
    [7, 8, 9]
]


def sum_grid(grid):
    suma = 0
    for row in grid:
        for value in row:
            suma += value
    return suma


def diagonal_sum(grid):
    suma = 0
    for i in range(len(grid)):
        suma += grid[i][i]
    return suma



def max_in_row(grid):
    maxy = []
    for row in grid:
        x = max(row)
        maxy.append(x)
    return maxy

print(max_in_row(grid))



liczby_1 = [1, 2]
liczby_2 = [3, 4]
liczby_3 = [5, 6]

wszystko = [liczby_1, liczby_2, liczby_3]

for list in wszystko:
    for number in list:
        print(number)
    















