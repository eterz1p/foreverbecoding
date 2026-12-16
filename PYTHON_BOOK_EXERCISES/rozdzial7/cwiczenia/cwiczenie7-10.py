responses = {}
polling = True
woli = 'preferancja'
lokacja = 'lokacja'
while polling:
    name = input("Jak masz na imie?: ")
    sea_mount = input("Wolisz morze czy góry?: ")
    vacation = input("Gdzie bys chcial poleciec na wakacje?: ")
    
    responses[name] = {woli:sea_mount, lokacja:vacation}

    while True:
        question = input("Czy chcesz wprowadzic kolejna osobe? (yes/no)")
        if question == 'no':
            polling = False
            break
        elif question == 'yes':
            polling = True
            break
        else:
            print("Wprowadz yes/no!")
print(responses)
for user, user_info in responses.items():
    print(f"Imie: {user.title()}")
    preferencja = user_info[woli]
    wakacje = user_info[lokacja]
    print(f"Góry czy Morze: {preferencja}")
    print(f"Chce na wakacje do: {wakacje}")

