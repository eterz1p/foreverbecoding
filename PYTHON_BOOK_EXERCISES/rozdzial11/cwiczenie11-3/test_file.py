from employee import Employee
import pytest

@pytest.fixture
def szef():
    """instancja szefa dostepna dla wszystkich testów (chyba...)"""
    szef = Employee('marek', 'komarek', 50000)
    return szef

def test_give_default_raise(szef):
    szef.give_raise()
    assert szef.salary == 55000

def test_give_custom_raise(szef):
    szef.give_raise(10000)
    assert szef.salary == 60000