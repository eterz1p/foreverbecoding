# kino!
#cennik: jesli masz mniej niz 7 lat placisz 15zł
#jesli masz mniej niz 18 lat placisz 30zl
#jesli jestes pelnoletni placisz 45zł
twoj_wiek = 65
if twoj_wiek < 7:
    price = 15
elif twoj_wiek < 18:
    price = 30
elif twoj_wiek >= 65:
    price = 15
elif twoj_wiek < 65:
    price = 45
print(f"Twoja cena to: {price}zł!")
