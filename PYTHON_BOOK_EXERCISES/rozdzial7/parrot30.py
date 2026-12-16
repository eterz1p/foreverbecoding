prompt = "Tell me something and i'll repeat back to you :D "
prompt += "\nInput 'quit' to end the program"
active = True
while active:
    parrot = input(prompt)
    if parrot != 'quit':
        print(parrot)
    else:
        active = False