szesciany = []
for wartosc in range(1,11):
    szescian = wartosc**3
    szesciany.append(szescian)
for szescian in szesciany:
    print(szescian)
szesciany_skrocone = [value**3 for value in range(1,11)]
print(szesciany_skrocone)

    