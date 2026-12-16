cities = {
    'new york': {
        'country': 'USA',
        'population': 11_258_000,
        'fact': 'they have a statue of liberty',
    },
    'paris': {
        'country': 'France',
        'population': 2_161_000,
        'fact': 'they have the eiffel tower',
    },
    'berlin': {
        'country': 'Germany',
        'population': 3_432_000,
        'fact': "i've never been there",
    },
}
for key, value in cities.items():
        print(key.title())
        print(f"{value['country']}, {value['population']}, {value['fact']}")
