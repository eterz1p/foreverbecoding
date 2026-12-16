#kopiowanie list using slice
lista = list(range(1 , 51))
print(lista)
lista_kopia = lista[:]
print(lista_kopia)
lista.append(51)
print(lista)
print(lista_kopia)
lista_kopia.append(52)
print(lista_kopia)
#bez slica
lista2 = list(range(1,26))
lista_kopia2 = lista2
lista_kopia2.append(26)
print(lista_kopia2)
print(lista2)