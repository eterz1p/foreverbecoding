def kanapka(*skladnik):
    print("robimy twoja kanapke ze składnikami:")
    for skladnik in skladnik:
        print(f"-{skladnik}")

kanapka('ser', 'ketchup')
kanapka('ser', 'ketchup', 'mieso', 'baranina')
kanapka()
