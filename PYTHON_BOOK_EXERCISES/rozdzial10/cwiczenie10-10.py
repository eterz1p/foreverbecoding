from pathlib import Path


def count_specific_word(file, word):
    """Podlicza ile znajduje sie podanego slowa w tekscie"""
    path = Path(file)
    try:
        tekst = path.read_text(encoding='utf-8')
    except UnicodeEncodeError:
        print("Zły rodzaj pliku, kodowania")
    except FileNotFoundError:
        print("Nie ma takiego pliku") 
    else:
        slowa_liczba = tekst.lower().count(word)
        print(f"słowo {word} znajduje sie {slowa_liczba} razy w tekscie {path}")   


file = input("Wybierz plik jaki chcesz sprawdzic ")
word = input("jakie slowo chcesz podliczyc? ")
count_specific_word(file, word)


