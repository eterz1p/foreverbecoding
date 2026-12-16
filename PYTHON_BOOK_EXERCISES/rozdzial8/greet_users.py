def greet_users(names):
    for name in names:
        print(f"Hello, {name.title()}!")


usernames = ['dawid', 'robert', 'amigo']
greet_users(usernames)