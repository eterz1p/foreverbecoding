import User

class Admin(User):
    def __init__(self, first_name, last_name, age, sex):
        super().__init__(first_name, last_name, age, sex)
        self.privilages = Privilages()


class Privilages:
    def __init__(self):
        self.privilages = ["can add post", "can delete post", "can ban user"]
    
    def get_privilages(self):
        for privilage in self.privilages:
            print(f"{privilage}")

