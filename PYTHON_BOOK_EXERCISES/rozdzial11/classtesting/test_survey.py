import pytest
from survey import AnonymousSurvey

@pytest.fixture
def vehicle_survey():
    """Bedzie to dostepne dla kazdego testu"""
    question = "Jakim pojazdem najczesciej sie poruszasz?"
    vehicle_survey = AnonymousSurvey(question)
    return vehicle_survey
    
def test_store_single_response(vehicle_survey):
    """Testuje czy dobrze zapisuje odpowiedzi na liscie"""
    vehicle_survey.store_responses('deska')
    assert 'deska' in vehicle_survey.responses

def test_store_three_responses(vehicle_survey):
    """Testuje czy dobrze zapisuje wiele odpowiedzi"""
    answers = ['Deska', 'Rower', 'Samochod']
    for answer in answers:
        vehicle_survey.store_responses(answer)
    for answer in answers:
        assert answer in vehicle_survey.responses