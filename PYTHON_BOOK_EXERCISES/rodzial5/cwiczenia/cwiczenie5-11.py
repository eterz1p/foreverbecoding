liczby = list(range(1, 10))
print(liczby)
for liczba in liczby:
    if liczba == 1:
        print(f"{liczba}st")
    elif liczba == 2:
        print(f"{liczba}nd")
    elif liczba == 3:
        print(f"{liczba}rd")
    else:
        print(f"{liczba}th")