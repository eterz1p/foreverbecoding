print("Daj mi 2 liczby a je podziele!")
print("type q to exit")

while True:
    first_number = input("Podaj 1sza liczbe")
    if first_number == 'q':
        break
    second_number = input("Podaj 2ga liczbe")
    if second_number == 'q':
        break    
    try:
        wynik = int(first_number) / int(second_number)
    except ZeroDivisionError:
        print("Nie mozesz dzielic przez zero")
    else:
        print(f"Twoj wynik to {wynik}")




