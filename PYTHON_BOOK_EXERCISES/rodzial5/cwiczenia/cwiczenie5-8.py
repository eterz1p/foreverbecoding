user_list = ['fred' , 'monika' , 'admin']
if user_list:
    for user in user_list:
        if user == 'admin':
            print(f"Hello {user}, chcesz zobaczyc raport?")
        else:
            print(f"Hello normal user: {user}")
else:
    print("nie masz uzytkownikow wariat")