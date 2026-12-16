unprinted_desings = ['car', 'statue', 'figurine']
printed_designs = []

while unprinted_desings:
    design = unprinted_desings.pop()
    print(f"printing {design}!")
    printed_designs.append(design)
print("Complete!")
for design in printed_designs:
    print(f"Stworzyłem {design}")