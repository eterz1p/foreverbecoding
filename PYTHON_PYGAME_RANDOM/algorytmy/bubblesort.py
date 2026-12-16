lista = [4, 1, 7, 5, 2, 5, 10, 1, 3, 1, 1, 1, 40, 55]

def bubblesort(lista):
    """Sortuje liste"""
    minus = 0
    pointer_one, pointer_two = 0, 1
    while minus < len(lista):
        while pointer_two < (len(lista) - minus):
            if lista[pointer_one] > lista[pointer_two]:
                lista[pointer_two], lista[pointer_one] = lista[pointer_one], lista[pointer_two]
                pointer_one += 1
                pointer_two += 1
            else:
                pointer_one += 1
                pointer_two += 1
        minus += 1
        pointer_one, pointer_two = 0, 1
    return lista

print(bubblesort(lista))
