#fibonacci
fibonacci = []
stop = 0

for num in range(0,2):
    fibonacci.append(num)
while True:
    if stop == 50:
        break
    else:
        x = fibonacci[-1] + fibonacci[-2]
        fibonacci.append(x)
        stop += 1
print(fibonacci)
print(len(fibonacci))

