rzeki = {
    'nile': 'egypt',
    'nawer': 'poland',
    'thames': 'england'
}
for rzeka, kraj in rzeki.items():
    print(f"The {rzeka.title()} runs through {kraj.title()}.")
for rzeka in rzeki.keys():
    print(f"{rzeka.title()}")
for kraj in rzeki.values():
    print(f"{kraj.title()}")
