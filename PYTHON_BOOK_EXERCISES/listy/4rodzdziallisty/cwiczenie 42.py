#cwiczenie 4.2 loopy
zwierzaki = ['pies']
zwierzaki.insert(0, 'kot')
zwierzaki.append('kon')
print(zwierzaki)
for zwierzak in zwierzaki:
    print(f"Zwierzak typu {zwierzak.title()} byłby świetnym kompanem")
print(f"\n{zwierzaki[0]}, {zwierzaki[1]}, {zwierzaki[2]}: wszystkie z tych zwierząt mają cztery łapy :)")