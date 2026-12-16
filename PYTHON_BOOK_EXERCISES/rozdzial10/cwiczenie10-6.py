#program dodający dwie liczby :D
print("Podaj dwie liczy a je do siebie dodam: ")
print("Wpisz 'q' aby opuscic program.")

while True:
    first_number = input("Pierwsza liczba: ")
    if first_number == 'q':
        print("siemano")
        break
    second_number = input("Druga liczba: ")
    if second_number == 'q':
        print("siemano")
        break
    else:
        try:
            wynik = int(first_number) + int(second_number)
        except ValueError:
            print("Musisz podać liczbe!")
        else:
            print(f"Wynik dodawania {first_number} i {second_number} to {wynik} :D")

