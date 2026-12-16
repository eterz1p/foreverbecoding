bibi = {
    'rasa': 'kot',
    'wlasciciel': 'eter zip',
    'kolor': 'braz', 
}
eter = {
    'rasa': 'kot',
    'wlasciciel': 'laura',
    'kolor': 'szary', 
}
kokos = {
    'rasa': 'pies',
    'wlasciciel': 'urszula',
    'kolor': 'biały', 
}
pets = [bibi, eter, kokos]
for pet in pets:
    print("Informacje o zwierzaku:")
    for key, value in pet.items():
        print(f"\t{key.title()}: {value.title()}")