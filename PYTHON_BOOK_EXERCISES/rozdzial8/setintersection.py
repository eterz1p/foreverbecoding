koty = {'bibi', 'eter', 'bialas', 'czarniuszek'}
koty2 = {'bialas', 'pimpek', 'eter', 'lolek'}

#printuje cechy wspolne 2 setów ZAPOAMIEJTAJ!!!

print(koty.intersection(koty2))

#printuje roznice setów

print(koty.difference(koty2))

#unia europejska setów tak zawana

print(koty.union(koty2))

empty_set = {} #ciekawostka to nie jest set tylko dictionary!
empty_set = set() #tak robisz empty seta nieintuicyjne ale dziwne
                  # takim sposobem mozna tez storzyc empty wszystko
empty_list = list()
empty_tuple = tuple()

#dictionary!

student ={'name':'eter zip', 'age': 26, 'phone':'999 999 999'}
print(student)
student['name'] = 'Maria'
print(student)
print(student.get('olek'))   #jak czegos nie znajdzie nie zwraca błędu!
student.update({'name':'eter zip', 'age': 35, 'phone':'999 999 999'})
print(student)