def my_animal(animal_type, animal_name):
    """Funkcja do zwierzaków!"""
    print(f"I have a {animal_type.title()}")
    print(f"Moj {animal_type.title()} ma na imie {animal_name.title()}")


my_animal('bibi', 'kot')

my_animal(animal_name='bibi', animal_type='kot')


def ocena_produktu(produkt_ocena, produkt='piwo'):
    """Funkcja do oceny produktów!"""
    print(f"Moj produkt to {produkt}")
    print(f"Daje mu ocene: {produkt_ocena}")

ocena_produktu(produkt='car', produkt_ocena='10/10')