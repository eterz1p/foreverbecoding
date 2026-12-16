prompt = "Napisz jakie słowo :D"
prompt += "\nNapisz 'quit' aby wyjsc"

while True:
    wiadomosc = input(prompt)
    if wiadomosc == 'quit':
        break
    else:
        print(f"Twoje slowo to: {wiadomosc}!")