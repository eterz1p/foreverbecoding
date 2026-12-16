def describe_city(name, country='Iceland'):
    print(f"{name.title()} is in {country.title()}")


describe_city('Reykjavik')
describe_city('New York', 'USA')
describe_city(name='Warszawa', country='Poland')
