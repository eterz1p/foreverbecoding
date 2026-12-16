def login_checker(login, users):
    """sprawdza czy taki login istnieje"""
    if login in users:
        return login
    else:
        return False
   
def password_checker(haslo, users, login):
    """sprawdza poprawnosc hasla"""
    if haslo == users[login]['haslo']:
        return True
    else:
        return False
    
def create_account(new_login, new_haslo, users):
    """Zakłada konto"""
    pass


def login_proper_form(login):
    """Sprawdza poprawnosc loginu"""
    if len(login) > 10:
        print("Login nie moze przekraczac 10 znaków!")
        return False
    if ' ' in login:
        print("Login nie moze zawierać spacji!")
        return False
    else:
        return login

def login_create_checker(login, users):
    """Sprawdza czy taki login istnieje ale w tworzeniu"""
    if login not in users:
        return login
    else:
        print("Taki login juz istnieje!")
        return False
    
def password_proper_form(haslo):
    """Sprawdza poprawnosc hasla"""
    if len(haslo) > 15:
        print("haslo nie moze przekraczac 15 znaków!")
        return False
    if ' ' in haslo:
        print("haslo nie moze zawierać spacji!")
        return False
    else:
        return haslo

