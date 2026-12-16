def make_pizza(*toppings):
    for index, topping in enumerate(toppings):
        print(f"{index+1} Kłade {topping}")

make_pizza(1,2,3,4,5)

def make_pizza2point0(size, *toppings):
    print(f"Make pizza size: {size} with the following:")
    for topping in toppings:
        print(f"- {topping}")


make_pizza2point0(16, 'mushrooms', 'pepperioni', 'cheese')