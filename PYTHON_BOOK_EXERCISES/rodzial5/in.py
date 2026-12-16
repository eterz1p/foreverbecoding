user_list = ['bibibubu' , 'riki' , 'eter' , 'tiki']
user_input_name = 'ciota'
if user_input_name in user_list:
    print("taka nazwa uzytkownika juz istnieje")
else:
    user_list.append(user_input_name)
    print("konto zalozone i dodane do bazy danych")
print(user_list)