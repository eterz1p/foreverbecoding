current_users = ['Kamil' , 'Eter Zip' , 'Dawid' , 'Kuba' , 'Grzesiek']
new_users = ['Eter Zip' , 'eter zip' , 'laura' , 'henryk' , 'zbigniew']
current_users_lower = [user.lower() for user in current_users]
new_users_lower = [user.lower() for user in new_users]
for nowy in new_users_lower:
    if nowy in current_users_lower:
        print(f"nick: {nowy} is already taken!")
    else:
        print(f"witaj na stronce {nowy}")