class User:
    """klasa usera"""
    def __init__(self, first_name, last_name, age, sex):
        """imie i nazwisko"""
        self.first_name = first_name
        self.last_name = last_name
        self.age = age
        self.sex = sex
        self.login_attempts = 0

    def  increment_login_attempts(self):
        """dodaje 1 do liczby logowania"""
        self.login_attempts += 1

    def reset_login_attempts(self):
        """resetuje licznik"""
        self.login_attempts = 0
    
    def describe_user(self):
        """wszystkie informacje o uzytkowniku"""
        print(f"Imie: {self.first_name}")
        print(f"Nazwisko: {self.last_name}")
        print(f"Wiek: {self.age}")
        print(f"Plec: {self.sex}")
        print(f"Proby logowania: {self.login_attempts}")
    
    def greet_user(self):
        """Metoda powitawcza"""
        if self.sex == "mezczyzna":
            print(f"Witaj spowrotem {self.first_name.title()}e {self.last_name.title()}")
        else:
            print(f"Witaj spowrotem {self.first_name.title()} {self.last_name.title()}")


class Privilages:
    def __init__(self):
        self.privilages = ["can add post", "can delete post", "can ban user"]
    
    def get_privilages(self):
        for privilage in self.privilages:
            print(f"{privilage}")


class Admin(User):
    def __init__(self, first_name, last_name, age, sex):
        super().__init__(first_name, last_name, age, sex)
        self.privilages = Privilages()