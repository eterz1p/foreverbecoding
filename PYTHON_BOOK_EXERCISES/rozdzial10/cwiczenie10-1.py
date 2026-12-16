#importujemy moduł pathlib and klase path
from pathlib import Path

#definiujemy path uzywajac importowanej klasy
file = Path("learning_python.txt")
contents = file.read_text()     #przerabiamy zawartosc na text (string)
 
for line in contents.splitlines(): #przerabiamy na pojedyncza linie i dla kazdej linii zamieniamy slowo python na c++
    print(line.replace('Python', 'C++'))



    