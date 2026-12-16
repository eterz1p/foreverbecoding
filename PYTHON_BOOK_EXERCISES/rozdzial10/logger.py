from pathlib import Path
import json
import loggerfunkcje as f

path = Path('users.json')
users = json.loads(path.read_text())
tries = 0
wybor = True
login_space = False

print("Witaj w bazie danych użytkowniku")
print("Chcesz sie zalogowac, czy stworzyc nowe konto?")

while True:

    while wybor:
        choice = input("1.nowe konto/2.zaloguj sie")
        if choice == '1':
            pass
        elif choice == '2':
            login_space = True
            wybor = False
        else:
            print("wybierz mądrze :)")

        while login_space:
            if tries == 3:
                login_space = False
            login = input("Podaj login: ")
            result_login = f.login_checker(login, users)
            if result_login:
                haslo = input("Podaj hasło: ")
                result_haslo = f.password_checker(haslo, users, login)
                if result_haslo:
                    print("Witaj uzytkowniku")
                    break
                else:
                    print("Złe haslo!")
                    tries += 1
                    print(f"Pozostało ci {3 - tries} prob")
            else:
                print("Zły login!")
                tries += 1
                print(f"Pozostało ci {3 - tries} prob")

    szansa = input("No i masz bana, podaj haslo to moze cie odbanujemy: ")
    if szansa == 'haslo':
        print("Mozesz sprobowac jeszcze raz")
        tries = 0
        login_space = True
    else:
        print("Zle haslo, elo")
        break
















