#range()
for value in range(6):
    print(value)
#range() jako veriable
liczby = list(range(1,6))
print(liczby)
gosc = list('bibibubu')
print(gosc)
    #even_numbers
even_numbers = list(range(0,22,2))      #trzecia wartosc w nawiasie mowi i odstepach miedzy liczbami
print(even_numbers)
    #odd_numbers
odd_numbers = list(range(1,22,2))
print(odd_numbers)
    #od 50 do 1000 co 50
moja_lista_liczb = list(range(50,1050,50))
print(moja_lista_liczb)
    #square numbers
square = []
for value in range(1,11):
    potega = value ** 2
    square.append(potega)
print(square)
    #+5 do listy
plus_piatki = []
for value in range(0,100):
    dodawanie = value + 5
    plus_piatki.append(dodawanie)
print(plus_piatki)
    #squarowanie skrócone
potegi = []
for value in range(1,11):
    potegi.append(value**2)
print(potegi)



