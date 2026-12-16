prompt = "Tell me something and i'll repeat back to you :D "
prompt += "\nInput 'quit' to end the program"
message = ""
while message != 'quit':
    message = input(prompt)
    if message != 'quit':
        print(message)
