liczba = 0
while liczba < 100000:
    liczba += 1
    if liczba % 5 != 0:
        continue
    print(liczba)