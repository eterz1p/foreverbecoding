favorite_languages = {
 'jen': 'python',
 'sarah': 'c',
 'edward': 'rust',
 'phil': 'python',
 }
for name in sorted(favorite_languages.keys()):
    print(f"Hello {name.title()}, posortowałem was!")
#powtarza sie value
print("\nTakie jezyki są na liscie:")
for value in favorite_languages.values():
    print(value.title())
#nie powtarza sie value
print("\nTakie jezyki są na liscie bez powtórzen:")
for value in set(favorite_languages.values()):
    print(value.title())