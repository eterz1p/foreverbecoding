    #lista kotów
koty = ['bibi bubu' , 'eter sweter' , 'bibi czarna' , 'bialasek' , 'czarniuszek']
print(f"Koty przed sortowaniem: {koty}")
    #lista kotów po sortowaniu alfabetycznym
koty.sort()
print(f"\nKoty po sortowaniu alfabetycznym: {koty}")
    #odwrotne sortowanie alfabetyczne od tylu
koty.sort(reverse=True)
print(f"\nKoty po sorotwaniu alfabetycznym od tyłu: {koty}")
    #sorted komenda
print(f"\n{sorted(koty)}")
    #sorted nie zmienia listy na amen
print(koty)
    #reverse komenda
koty.reverse()
print(koty)
    #znowu odwrocenie listy
koty.reverse()
print(koty)
    #len komenda (liczy liste)
liczba_kotow = len(koty)
print(f"\nPodliczona lista: {liczba_kotow}")
