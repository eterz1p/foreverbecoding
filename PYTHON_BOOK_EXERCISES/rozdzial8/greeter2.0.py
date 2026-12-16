def get_formatted_name(first_name, last_name):
    full_name = f"{first_name} {last_name}"
    return full_name.title()

while True:
    print("Input your name pls")
    print("(enter 'q' at any time to quit)")
    f_name = input("Podaj imie: ")
    if f_name == 'q':
        break
    l_name = input("Podaj nazwisko: ")
    if l_name == 'q':
        break
    formatted_name = get_formatted_name(f_name, l_name)
    print(f"Hello, {formatted_name}!")