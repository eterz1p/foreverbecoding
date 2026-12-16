grid = [
    [[1, 2], [3, 4]],
    [[5, 6], [7, 8]],
    [[9, 0], [1, 2]],
    [[3, 4], [5, 6]]
]

numbers = [[10, 3], [7, 1], [9, 4], [2, 8], [5, 6]]

allin = [liczba + 1 for lista in numbers for liczba in lista]


print(allin)


for liczba in range(0,4):
    print(liczba)