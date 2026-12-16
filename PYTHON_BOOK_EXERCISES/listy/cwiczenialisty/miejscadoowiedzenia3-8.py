    #lista miejsc które chciałbym odwiedzic
miejsa_zwiedzanie = []
miejsa_zwiedzanie.append('japonia')
miejsa_zwiedzanie.append('usa')
miejsa_zwiedzanie.append('korea')
miejsa_zwiedzanie.append('chiny')
miejsa_zwiedzanie.append('meksyk')
print(f"Lista miejsc ktore chcialbym odwiedzic (oryginalna lista): {miejsa_zwiedzanie}")
    #sortowanie alfabetyczne (chwilowe)
print(f"Lista miejsc ktore chcialbym odwiedzic (alfabetycznie): {sorted(miejsa_zwiedzanie)}")
print(f"Lista pozostaje bez zmian: {miejsa_zwiedzanie}") #lista pozostaje bez zmian po uzyciu komendy sorted
    #sortowanie alfabetyczne (chwilowe, odwrocone)
print(f"Lista miejsc ktore chcialbym odwiedzic (odwrocony alfabet): {sorted(miejsa_zwiedzanie, reverse=True)}")
print(f"Lista pozostaje bez zmian: {miejsa_zwiedzanie}") #lista pozostaje bez zmian po uzyciu komendy sorted
    #odwrocenie listy (zmiana stała listy)
miejsa_zwiedzanie.reverse()
print(f"Odwrócona lista oryginalna: {miejsa_zwiedzanie}")
    #wracamy do poprzedniego stanu komenda reverse
miejsa_zwiedzanie.reverse()
print(f"Kolejne obrócenie wraca do stanu oryginalnego: {miejsa_zwiedzanie}")
    #alfabetyczne ulozenie listy (zmiana stala)
miejsa_zwiedzanie.sort()
print(f"Lista miejsc które chciałbym odwiedzic (alfabetycznie, zmiana stała): {miejsa_zwiedzanie}")
    #odwrocony alfabet (zmiana stała)
miejsa_zwiedzanie.sort(reverse=True)
print(f"Lista miejsc które chciałbym odwiedzic (odwrocony alfabet, zmiana stała): {miejsa_zwiedzanie}")
podliczone_miejsca = len(miejsa_zwiedzanie)
print(podliczone_miejsca)
    #zabawa
za_drogie = 'usa'
miejsa_zwiedzanie.remove(za_drogie)
miejsa_zwiedzanie.remove('korea')
del miejsa_zwiedzanie[1]
print(miejsa_zwiedzanie)
miejsa_zwiedzanie.insert(2, 'brazylia')
print(miejsa_zwiedzanie)
miejsa_zwiedzanie[0] = 'lizbona'
print(miejsa_zwiedzanie)
print(miejsa_zwiedzanie[0].title())
print(miejsa_zwiedzanie[2])
podliczenie = len(miejsa_zwiedzanie)
print(podliczenie)











