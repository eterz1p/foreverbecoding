def order_pizza(size, *toppings, **details):
    """Buduje pizze"""
    print(f"Your pizza is a size {size}")
    print("with the following toppings:")
    for topping in toppings:
        print(f"- {topping}")
    print("And following details of delivery:")
    for key, value in details.items():
        print(f"{key}- {value}")

order_pizza("XLL", "cheeese", "ser", "modmoasele",tip=5, adress="uhowo")

# *args jedna gwizadka to lista mozesz dodac ile chcesz 
# **kwargs dwie gwiazki tez mozesz dodac ile chcesz i to jest traktowane jako dictionary


nums = [1, 3, 5, 7, 8, 9]
nums2 = [num for num in nums if num > 7]
print(nums2)