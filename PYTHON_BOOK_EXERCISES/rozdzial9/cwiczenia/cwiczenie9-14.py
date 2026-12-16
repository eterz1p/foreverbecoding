from random import choice

loteria = [1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 'a', 'b', 'c', 'd', 'e']
wygrana = []

while True:
    numerek = choice(loteria)
    wygrana.append(numerek)
    if len(wygrana) == 4:
        break

for i in wygrana:
    print(i, end='')