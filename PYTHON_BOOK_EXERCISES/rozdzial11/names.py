from greet_user import full_name

while True:
    print("imput your name and last")
    print("type 'q' to quit")
    first = input("Enter your name: ")
    if first == 'q':
        break
    last = input("Enter your second: ")
    if last == 'q':
        break
    middle = input("Middle name(leave empty if none): ")
    if middle == 'q':
        break
        
    formatted_name = full_name(first, last, middle)
    print(f"Here's your formatted name: {formatted_name}")
    break

