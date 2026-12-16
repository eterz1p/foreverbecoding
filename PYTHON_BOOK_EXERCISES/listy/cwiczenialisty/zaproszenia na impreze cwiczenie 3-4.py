    #lista gosci
goscie = ['adam' , 'kamil' , 'eter zip' , 'eter zip' , 'kinga']
print(f"Lista gosci: {goscie}")
    #zaproszenia
for gosc in goscie:
    print(f"Zapraszam Cię na impreze {gosc.title()}!")
    #osoba która nie może przyjsc
print(f"\nNiestety {goscie[3].title()} nie zjawi się na imprezie...")
del goscie[3]
    #dodanie nowej osoby do listy
goscie.insert(3, 'lukasz')
print(f"\n Nowa lista gosci: {goscie}")
    #nowe zaproszenia
for gosc in goscie:
    print(f"Zapraszam Cię na impreze {gosc.title()}!")
    #informacja o wiekszym stole
print(f"\nUwaga zaproszeni: {goscie}, znalazlem wiekszy stol!")
    #nowi goscie
goscie.insert(0, 'marek koszmarek')
goscie.insert(3, 'zuzia')
goscie.append('szczurek')
print(f"\nNowa lista zaproszonych: {goscie}")
    #nowe zaproszenia po informacji o wiekszym stole
for gosc in goscie:
    print(f"Zapraszam Cię na impreze {gosc.title()}!")
    #no niestety tylko 2 goscie moge zaproic
print("\nNiestety moge zaprosic tylko dwie osoby... Stól jednak sie nie zjawi")
    #odpadanie gosci i wiadomosci
gosc_szczurek = goscie.pop()
print(f"\nNiestety {gosc_szczurek.title()} ale odpadasz, sorry")
gosc_kinga = goscie.pop()
print(f"Niestety {gosc_kinga.title()} ale odpadasz, sorry")
gosc_lukasz = goscie.pop()
print(f"Niestety {gosc_lukasz.title()} ale odpadasz, sorry")
gosc_eterzip = goscie.pop()
print(f"Niestety {gosc_eterzip.title()} ale odpadasz, sorry")
gosc_zuzia = goscie.pop()
print(f"Niestety {gosc_zuzia.title()} ale odpadasz, sorry")
gosc_kamil = goscie.pop()
print(f"Niestety {gosc_kamil.title()} ale odpadasz, sorry")
    #informacja do pozostałych gosci
for gosc in goscie:
    print(f"Hej, {gosc.title()} ty zostajesz!")
    #usuniecie wszystkich z listy
del goscie[0]
del goscie[0]
print(f"\nPusta lista: {goscie}")









 



