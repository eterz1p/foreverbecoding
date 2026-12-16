lista = [1, 2, 7, 8, 4, 5, 6, 1, 1, 1, 10, 12, 14, 15, 56, 66, 88, 99, 100, 101, 120, 130, 170, 180, 190, 200]

# Działa tylko przy posortowanych listach

def binary_search(n, array):
    """przeszukuje posortowana liste w poszukiwaniu n"""
    lower_point = 0
    upper_point = len(array) - 1 

    while lower_point <= upper_point:
        midpoint = (lower_point + upper_point) // 2

        value_at_midpoint = array[midpoint]

        if n < value_at_midpoint:
            upper_point	 =	midpoint - 1  
        elif n > value_at_midpoint:
            lower_point = midpoint + 1 
        elif n == value_at_midpoint:
            return value_at_midpoint
        
print(binary_search(2, lista))


        


