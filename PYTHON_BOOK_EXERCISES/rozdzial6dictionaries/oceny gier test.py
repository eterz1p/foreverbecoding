spis_gier = {
    'dwarffortress': '10/10',
    'keeperrl': '10/10',
    'factorio': '10/10',
    'kenshi': '10/10',
    'cs2': '',
}
for nazwa, ocena in spis_gier.items():
    if ocena == '':
        print(f"{nazwa.title()} nie ma oceny")
    elif ocena == '10/10':
        print(f"{nazwa.title()} to perełka")
    else:
        print(f"{nazwa.title()} to dobra gra")