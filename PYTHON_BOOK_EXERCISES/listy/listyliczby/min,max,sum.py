    #potegi do 3/od 1 do 10
potegi_do_trzeciej = []
for wartosci in range(1,11):
    potegi_do_trzeciej.append(wartosci**3)
print(potegi_do_trzeciej)
    #min,max,sum test
min = min(potegi_do_trzeciej)
max = max(potegi_do_trzeciej)
sum = sum(potegi_do_trzeciej)
print(min)
print(max)
print(sum)
    #skrócone jeszcze bardziej potegi do 3
skrocone_potegi = [potega**3 for potega in range(1,11)]
print(skrocone_potegi)
