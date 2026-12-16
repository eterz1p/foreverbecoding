#list in a dictionary!
pizza = {
    'crust': 'thick',
    'toppings': ['mushrooms', 'extra cheese'],
}
print(f"zamowiles {pizza['crust']} with "
    "the following toppings:")
for topping in pizza['toppings']:
    print(f"{topping.title()}")