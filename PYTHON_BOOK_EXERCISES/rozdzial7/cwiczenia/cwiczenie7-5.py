kino = True
proby = 0
print("Witamy w kinie")
while kino:
    wiek = (input("Podaj swoj wiek! (wpisz 'quit' aby opuscic program)"))
    if wiek == 'quit':
        break
    wiek = int(wiek)
    if proby == 3:
        kino = False
        print("Skonczyly ci sie proby!")
    elif wiek < 3:
        print("Twoj bilet jest darmowy")
        proby += 1
    elif 3 <= wiek <= 12:
        print("Twoj bilet kosztuje 10zł")
        proby += 1
    elif wiek > 12:
        print("Twoj bilet kosztuje 15zł")
        proby += 1
