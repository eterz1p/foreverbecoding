def describe_pet(pet_name, animal_type='dog'):
    print(f"I have a {animal_type}")
    print(f"My {animal_type}'s name is {pet_name.title()}")


describe_pet('koks')
describe_pet(pet_name='koks')
describe_pet('dyzio', 'papuga')
describe_pet(pet_name='dyzio', animal_type='papuga')
describe_pet(animal_type='papuga', pet_name='dyzio')