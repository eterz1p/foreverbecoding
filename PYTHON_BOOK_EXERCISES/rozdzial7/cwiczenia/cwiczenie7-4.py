print("Wybierz sładniki na pizze!")
print("Wpisz 'quit' aby wyjsc")
wybieraczka = True
while wybieraczka:
    skladnik = input("Podaj składnik: ")
    if skladnik == 'quit':
        wybieraczka = False
        print("No to elo")
    else:
        print(f"Dodamy {skladnik} do pizzy!")
