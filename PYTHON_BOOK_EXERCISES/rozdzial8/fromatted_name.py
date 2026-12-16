def get_formatted_name(first_name, last_name):
    """Return funkcja!!!"""
    full_name = f"{first_name} {last_name}"
    return full_name.title()


naukowiec = get_formatted_name('marie', 'curie')
print(naukowiec)