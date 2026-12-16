def simulate_printing(unprinted, printed):
    while unprinted:
        design = unprinted.pop()
        print(f"wyprintowalem {design}")
        printed.append(design)

def simulate_cos(printed):
    for rzecz in printed:
        print(rzecz)

unprinted_desings = ['car', 'statue', 'figurine']
printed_designs = []


simulate_printing(unprinted_desings[:], printed_designs)
simulate_cos(printed_designs)

print(unprinted_desings)
