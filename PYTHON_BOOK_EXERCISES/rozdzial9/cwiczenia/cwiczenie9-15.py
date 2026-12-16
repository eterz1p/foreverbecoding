from random import choice

loteria = [1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 'a', 'b', 'c', 'd', 'e']
los = []
my_ticket = [5, 7, 'b', 'd']
timer = 0

while True:
    timer += 1
    los.append(choice(loteria))
    if len(los) == 4 and los != my_ticket:
        los.clear()
    elif len(los) == 4 and los == my_ticket:
        break

print(los)
print(my_ticket)
print(timer)
    


