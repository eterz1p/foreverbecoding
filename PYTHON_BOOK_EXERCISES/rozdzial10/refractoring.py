from pathlib import Path
import json


def get_stored_user():
    """Znajduje juz zapisanego usytkownika"""
    path = Path('yolo.json')
    if path.exists():
        contents = path.read_text()
        username = json.loads(contents)
        return username
    else:
        return None
    
def get_new_username(path):
    """Zapisuje nowego uzytkownika"""
    usernameik = input("What is your name? ")
    contents = json.dumps(usernameik)
    path.write_text(contents)
    return usernameik

def greet_user():
    """Greets user by name"""
    path = Path('yolo.json')
    username = get_stored_user()
    if username:
        print(f"Welcome back {username}")
    else:
        username = get_new_username(path)
        print(f"We'll remember you when you come back, {username}!")

greet_user()



