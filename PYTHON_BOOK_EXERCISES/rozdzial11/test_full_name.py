from greet_user import full_name

def test_first_last_name():
    """Testuje funkcje full_name"""
    formated_name = full_name('eter', 'zip')
    assert formated_name == 'Eter Zip'