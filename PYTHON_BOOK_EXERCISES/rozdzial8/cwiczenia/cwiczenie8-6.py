def city_country(city, country):
    full = f"{city}, {country}"
    return full.title()

usa = city_country(city='new your', country='USA')
print(usa)
polska = city_country('warszawa', 'polska')
print(polska)
niemcy = city_country('berlin', 'niemcy')
print(niemcy)
