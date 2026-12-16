messages = ['co tam?', 'jak tam?', 'co robisz?']
sent = []

def show_messages(messages):
    for message in messages:
        print(message.capitalize())
    while messages:
        message = messages.pop()
        sent.append(message)


show_messages(messages[:])

print(messages)
print(sent)