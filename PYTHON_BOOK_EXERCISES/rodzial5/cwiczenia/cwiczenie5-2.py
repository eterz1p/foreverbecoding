#stringi
wiadomosc_1 = "Siema Eniu"
wiadomosc_2 = "siema eniu"
print(wiadomosc_1 == wiadomosc_2) #false
print(wiadomosc_1 != wiadomosc_2) #true
print(wiadomosc_1.lower() == wiadomosc_2) #true
#liczby
value_1 = 5
value_2 = 10
print(value_1 == value_2) #false
print(value_1 != value_2) #true
print(value_1 > value_2) #false
print(value_1 < value_2) #true
print(value_1 >= value_2) #false
print(value_1 <= value_2) #true
print(value_1 > value_2 or value_1 < value_2) #true
print(value_1 <= value_2 and value_1 != value_2) #true
