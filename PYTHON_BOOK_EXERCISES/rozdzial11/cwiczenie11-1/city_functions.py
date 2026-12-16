def city_format(city, country, population=None):
    """Foramtuje ladnie nazwe miasta i kraj :D"""
    if population:
        fullcountry = f"{city.title()}, {country.title()} - population {population}"
    else:
        fullcountry = f"{city.title()}, {country.title()}"
    return fullcountry