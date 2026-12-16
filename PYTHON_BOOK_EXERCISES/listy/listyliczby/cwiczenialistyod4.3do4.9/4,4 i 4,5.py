#4.4 i 4.5
jeden_milion = list(range(1,1_000_001))
for liczba in jeden_milion:
    print(liczba)
poczatek = min(jeden_milion)
koniec = max(jeden_milion)
suma = sum(jeden_milion)
print(f"To poczatek: {poczatek} a to koniec: {koniec} a to {suma}!")
    