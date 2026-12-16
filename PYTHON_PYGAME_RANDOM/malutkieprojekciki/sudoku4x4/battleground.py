import random

row_1 = [0, 1, 3, 0]

while sum(row_1) != 10:
    row_copy = row_1[:]
    unique = []
    dupes = []
    for index, int in enumerate(row_copy):
        if int == 0:
            row_copy.pop(index)
            row_copy.insert(index, random.randint(1,4))
    if sum(row_copy) != 10:
        row_copy = row_1[:]
    else:
        for int in row_copy:
            if int not in unique:
                unique.append(int)
            else:
                dupes.append(int)
    if len(unique) != len(row_1):
        row_copy = row_1[:]
    else:
        row_1 = row_copy

print(row_1)


