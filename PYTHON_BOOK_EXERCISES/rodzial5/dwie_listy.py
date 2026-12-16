dostepne_galki = ['czekoladowa' , 'cytrynowa' , 'pistacjowa' , 'waniliowa' ,
'pomaranczowa' , 'truskawkowa' , 'orzechowa']
zamowione_galki = ['czekoladowa' , 'pistacjowa' , 'burzuazyjna']
for zamowiona_galka in zamowione_galki:
    if zamowiona_galka in dostepne_galki:
        print(f"Dodajemy twoja gałke do zamowienia: {zamowiona_galka}")
    else:
        print(f"nie ma twojej galki na liscie: {zamowiona_galka}")