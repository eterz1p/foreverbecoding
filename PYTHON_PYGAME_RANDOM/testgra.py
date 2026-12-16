# from random import randint

# def tri_recursion(k):
#     if(k>0):
#         result = k + tri_recursion(k-1)
#         print(result)
#     else:
#         result = 0
#     return result

# tri_recursion(10)

# def factorial(x):
#     result = 1
#     if x > 0:
#         for y in range(1, x + 1):
#             result = result * y
#     return result



def fuk(x):
    if x == 0:
        return 0
    else:
        return fuk(x-1)
    

print(fuk(100))




