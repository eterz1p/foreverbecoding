responses = {}
polling_active = True
while polling_active:
    name = input("Whats your name?")
    response = input("Which moutain would you like to climb someday?")
    height = input("ile wysokosci?")

    responses[name] = [response, height]

    repeat = input("Would you like to enter another person? (yes/no)")
    if repeat == 'no':
        polling_active = False
print("=====Polling Results=====")
for name, response in responses.items():
    print(f"{name} would like to climb {response}!")
print(responses)