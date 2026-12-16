#lista pizzy
pizzas = ['capriciosa' , 'pepperoni' , 'wiejska', 'hawajska']
print(f"{pizzas}\n")
#loopy
for pizza in pizzas:
    print(pizza)
for pizza in pizzas:
    print(f"\nBardzo lubie pizze: {pizza.title()}!")
#pare zdan po za loopem (brak indentu)
print(f"\nNajabrdziej z nich wszystkich lubie {pizzas[1].title()}.\nZaraz po niej jest {pizzas[0].title()}.\nA na trzecim miejscu mamy pizze {pizzas[2].title()}.\nW zasadzie to lubie wszystkie pizze!")
#kopiowanie listy cwiczenie 4-11
friend_pizzas = pizzas[:]
pizzas.append('napoletana')
friend_pizzas.append('rzymska')
print("\nMoje ulubione pizze to:")
for pizza in pizzas:
    print(pizza)
print("\nUlubione pizze moich przyjaciół to:")
for pizza in friend_pizzas:
    print(pizza)



