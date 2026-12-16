def build_person(first_name, last_name):
    """Takes input and make a dictionary"""
    person = {'first': first_name, 'last': last_name}
    return person

ziomek = build_person('eter', 'zip')
print(ziomek)

def build_person20(first_name, last_name, age=None):
    """Takes input and make a dictionary"""
    if age:
        person = {'first': first_name, 'last': last_name, 'age': age}
    else:
        person = {'first': first_name, 'last': last_name}
    return person

ziomek2 = build_person20('eter', 'zip')
print(ziomek2)

def build_person(first_name, last_name, age=None):
 """Return a dictionary of information about a person."""
 person = {'first': first_name, 'last': last_name}
 if age:
    person['age'] = age
 return person
musician = build_person('jimi', 'hendrix')
print(musician)