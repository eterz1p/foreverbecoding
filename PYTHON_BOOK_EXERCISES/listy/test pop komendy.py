    #test pop komendy
kolory = ["czarny", "zieloy" , "czerwony" , "niebieski"]
print(kolory)
kolory_pop = kolory.pop()
najgorszy_kolor = kolory.pop(1)
print(kolory)
print(kolory_pop)
ulubiony_kolor = kolory_pop
print(f"Moj ulubiony kolor to {ulubiony_kolor.title()}!")
print(f"Najbardziej znienawidzony kolor to {najgorszy_kolor.title()}!")