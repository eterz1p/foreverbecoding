grid = [
    [1, 2, 3, 4],
    [5, 6, 7, 8],
    [9, 0, 1, 2],
    [3, 4, 5, 6]
]
pojedyncze = [ele for sub in grid for ele in sub]
pojedynek = []

for listy in grid:
    for liczba in listy:
        pojedynek.append(liczba)

print(pojedynek)
for index, item in enumerate(pojedynek):
    print(index + 1, item)






def grid_display (grid):
    """Funkcja do wyswietlania grida"""
    for item in grid:
        print(item)



literki = [['a', 'b'], ['c', 'd'], ['e', 'f']]

rozbite_literki = [[literka] for lista in literki for literka in lista]

roz = []
for sub in literki:
    for literka in sub:
        roz.append(literka)
print(roz)

grid2 = [
    [1, 1, 1, 1],
    [2, 2, 2, 2],
    [3, 3, 3, 3],
    [4, 4, 4, 4]
]

# Transpose the grid
grid2 = [[grid2[j][i] for j in range(len(grid2))] for i in range(len(grid2[0]))]
print(grid2)



    



