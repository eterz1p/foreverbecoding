#prototyp logowania na strone :)
#najpierw importujemy moduły
from pathlib import Path
import json
import loggerfunkcje as f

#importujemy json's z danymi userów
path = Path('users.json')
users = json.loads(path.read_text())

#variable
log_in = False
create_account = False
tries = 0

#standardowe prompty
print("Witaj w bazie danych ;)")
print("Chciałbyś sie zalogować czy założyc nowe konto?")
print("wybierz 1, 2 lub 3")

#kinda menu głowne
while True:
    choice = input("1.nowe konto\n2.zaloguj sie\n3.wyjdz\n")
    if choice.strip() == '1':
        print("Witaj w zakładaniu konta")
        create_account = True
    elif choice.strip() == '2':
        log_in = True
    elif choice.strip() == '3':
        print("Zapraszamy ponownie :)")
        break
    elif choice.strip() == 'sekretnehaslo':
        tries = 0
    else:
        print("Zly wybór")
#wejscie do konta    
    while log_in:
        if tries == 3:
            print("Wykorzystałes limit!")
            log_in = False
        elif tries < 3:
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
#tworzenie konta
    while create_account:
        login = input("Wybierz swoj nowy login: ")
        login = f.login_proper_form(login)
        final_login = f.login_create_checker(login, users)
        if final_login:
            haslo = input("Podaj swoje nowe hasło: ")
            final_haslo = f.password_proper_form(haslo)
            if final_haslo:
                users[final_login.lower()] = {"haslo": final_haslo}
                path.write_text(json.dumps(users))
                print("Twoje konto zostało pomyślnie założone")
                create_account = False
            
            


