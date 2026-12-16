spis_gier = {
    'dwarffortress': '10/10',
    'keeperrl': '8/10',
    'factorio': '10/10',
    'kenshi': '10/10',
    'cs2': '1/10',
}
perelki = '10/10'
for nazwa, oceny in spis_gier.items():
    if oceny == perelki:
        print(f"{nazwa.title()} to perełka!")
    else:
        print(f"{nazwa.title()} to dobra gra!")
