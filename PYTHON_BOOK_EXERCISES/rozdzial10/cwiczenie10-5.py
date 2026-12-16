from pathlib import Path

imiona = [] #while loop do zbierania 10 imion
while len(imiona) < 10:
    imie = input("Podaj swoje imie (Maksymalnie 10 gosci): ")
    imiona.append(imie.title().strip())

path = Path("guests.txt") #tworzy sciezke do txt

goscie = '\n'.join(imiona) #robi z listy jednego stringa z nowymi liniami

path.write_text(goscie) #zapisuje w txt podanym wyzej rezultat

