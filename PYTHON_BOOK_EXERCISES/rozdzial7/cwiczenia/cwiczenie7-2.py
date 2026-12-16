ilosc_osob = input("Ile osob bedzie w pana grupie?")
ilosc_osob = int(ilosc_osob)
if ilosc_osob > 8:
    print("Musicie panstwo troche poczekac")
elif ilosc_osob <= 0:
    print("Pan chyba zartuje :)")
else:
    print("Oto panstwa stolik!")