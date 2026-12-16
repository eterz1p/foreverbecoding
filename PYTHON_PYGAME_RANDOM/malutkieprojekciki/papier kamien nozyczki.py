prompt = "Witaj w grze 'Papier, Kamien, Nożyce!"
prompt += "\nChcesz zagrac? TAK/NIE "
prompt_odp = input(prompt)
if prompt_odp == 'TAK':
    gra = True
elif prompt_odp == 'NIE':
    gra = False
while gra:    
    input1 = input("Graczu 1 wybierz P, K lub N: ")
    input2 = input("Graczu 2 wybierz P, K lub N: ")
    gracz1 = input1.lstrip()
    gracz2 = input2.lstrip()
    gracz1 = gracz1.lower()
    gracz2 = gracz2.lower()
    if gracz1 == gracz2:
        print("Remis")
    elif gracz1 == 'p' and gracz2 == 'k':
        print("wygrywa gracz1")
    elif gracz1 == 'k' and gracz2 == 'n':
        print("wygrywa gracz1")
    elif gracz1 == 'n' and gracz2 == 'p':
        print("wygrywa gracz1")
    else:
        print("Wygrywa gracz2")
    prompt_end = "Chcesz zagrac jeszcze raz? TAK/NIE "
    prompt_end_odp = input(prompt_end)
    if prompt_end_odp == 'TAK':
        gra = True
    elif prompt_end_odp == 'NIE':
        gra = False



