from random import choice

loteria = [1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i']
los = []
my_ticket = [2, 1, 'b', 'd', 6]
attempts = 0

while my_ticket != los:
    attempts += 1
    los = [choice(loteria) for i in range(len(my_ticket))]



print(los)
print(my_ticket)
print(attempts)