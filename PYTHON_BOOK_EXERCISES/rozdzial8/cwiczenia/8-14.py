def make_car(firma, model, **samochod_info):
    samochod_info['firma'] = firma
    samochod_info['model'] = model
    return samochod_info

subaru = make_car('subaru', 'forester', color='blue', pakiet=True)
print(subaru)