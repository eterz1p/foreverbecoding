unconfirmed_users = ['alice', 'brian', 'cadence']
confirmed_users = []
while unconfirmed_users:
    new_user = unconfirmed_users.pop()
    print(f"Weryfikujemy {new_user}")
    confirmed_users.append(new_user)
print(unconfirmed_users)
print(confirmed_users)
for confirmed_user in confirmed_users:
    print(f"Hello, {confirmed_user.title()}")
