favourite_languages = {
    'Robert': 'c',
    'eter zip': 'c++',
    'eter zip 2': 'python',
    'laura': 'gitara',
    }
print(f"Robert favourtie language is {favourite_languages['Robert'].title()}")

dawid_osoba = favourite_languages.get('dawid', 'taka osoba nie istnieje na liscie')
print(dawid_osoba)

for key, value in favourite_languages.items():
    print(f"Imie:{key}\nUlubiony język:{value}\n\n")
ziomki = ['Robert', 'eter zip 2']
for imie in favourite_languages.keys(): #moze tez byc bez method .keys()
    print(imie.title())