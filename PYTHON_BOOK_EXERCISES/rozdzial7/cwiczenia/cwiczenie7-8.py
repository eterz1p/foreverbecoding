sandwich_orders = ['tuna', 'pastrami', 'brocolli', 'ham', 'friut', 'pastrami', 'pastrami']
finished_orders = []
pastrami = False
if pastrami == False:
    print("Przepraszamy, nie mamy Pastrami!")
while 'pastrami'  in sandwich_orders:
    sandwich_orders.remove('pastrami')
while sandwich_orders:
    sandwich_type = sandwich_orders.pop()
    finished_orders.append(sandwich_type)
    print(f"Zrobilismy twoja kanapke z {sandwich_type}!")
print(finished_orders)
print(sandwich_orders)