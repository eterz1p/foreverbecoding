from city_functions import city_format

def test_city_format():
    """testuje funkcje city_format"""
    formated_city = city_format('leeds', 'uk')
    assert formated_city == 'Leeds, Uk'

def test_city_format_with_population():
    """testuje funkcje city_format z podana populacja"""
    formated_city = city_format('leeds', 'uk', 812_000)
    assert formated_city == 'Leeds, Uk - population 812000'
