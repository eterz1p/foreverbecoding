#slice list
cs_gracze = ['get_right' , 'dev1ce' , 'monesy' , 'frozen' , 's1mple']
print(cs_gracze[0:3])
print(cs_gracze[1:3])
print(cs_gracze[:4])
print(cs_gracze[2:])
print(cs_gracze[-3:]) #to zawsze da koncowke listy niewazne jak bardzo sie powiekszy!!
print(cs_gracze[0:5:2]) #trzecia wartosc w slice mowi ile przeskakuje
#mozna loopowac
print("\nOto lista graczy w moim teamie:")
for gracz in cs_gracze[:3]:
    print(gracz.title())
#zabawa high score
wyniki = [1234 , 3593 , 6534 , 3424 , 3243 , 4324 , 3243 , 3213]
posortowane_wyniki = sorted(wyniki, reverse=True) #sortuje chwilowo liste do nowego variable
print(posortowane_wyniki[:3]) #z nowego posortowanego variable bierze top trzy wyniki
print(wyniki)
