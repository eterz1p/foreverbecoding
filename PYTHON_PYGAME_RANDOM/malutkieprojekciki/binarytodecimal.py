input = '1011'
binary = []
for x in input:
    binary.append(x)
if binary[0] == '1':
    i1 = 1
else:
    i1 = 0
if binary[1] == '1':
    i2 = 1
else:
    i2 = 0
if binary[2] == '1':
    i3 = 1
else:
    i3 = 0
if binary[3] == '1':
    i4 = 1
else:
    i4 = 0
wynik = (i1*2**3)+(i2*2**2)+(i3*2**1)+(i4*2**0)
print(wynik)

