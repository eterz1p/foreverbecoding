favorite_languages = {
 'jen': ['python', 'rust'],
 'sarah': ['c'],
 'edward': ['rust', 'go'],
 'phil': ['python', 'haskell'],
 }
for key, value in favorite_languages.items():
    if len(value) <= 1:
        print(f"Ulubiony język {key.title()} to:")
    else:
        print(f"Ulubione języki {key.title()} to:")
    for language in value:
        print(language.title())