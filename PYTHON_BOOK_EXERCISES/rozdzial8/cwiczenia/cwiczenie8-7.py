def make_album(artist_name, album_title, songs_number=None, favourite_song=None):
    album = {'artist name': artist_name, 'album name': album_title}
    if songs_number:
        album['songs'] = songs_number
    if favourite_song:
        album['fovourite'] = favourite_song
    return album


savage = make_album('21savage', 'without warning', 13, 'blicky')
print(savage)
tool = make_album('tool', '1000days')
print(tool)

while True:
    print("Podaj swoj ulubiony album!")
    print("(enter 'q' to quit anytime!)")
    jeden = input("Podaj imie artysty: ")
    if jeden == 'q':
        break
    dwa = input("Podaj album artysty: ")
    if dwa == 'q':
        break
    #od tego momentu opcjonalnie
    trzy = input("Podaj liczbe piosenek na albumie (opcjonalne): ")
    if trzy == 'q':
        break
    cztery = input("Podaj twoja ulubiona piosenke (opcjonalne): ")
    if cztery == 'q':
        break
    twoj_album = make_album(jeden, dwa, trzy, cztery)
    print(twoj_album)