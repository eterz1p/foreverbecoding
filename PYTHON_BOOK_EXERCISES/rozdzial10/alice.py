from pathlib import Path

txts = ["alice.txt", "guest.txt", "learning_python.txt", "ssij.txt"]
missing_text = Path("missing_text.txt")

def count_words(path):
    """Funkcja podliczająca słowa w pliku txt"""
    try:
        contents = path.read_text()
    except FileNotFoundError:
        print(f"Sorry file {path} does not exist.")
    except UnicodeDecodeError:
        missing_text.write_text(str(path))
    else:
        #podlicz słowa w książce
        words = contents.split()
        counted_words = len(words) 
        print(f"{path} zawiera około {counted_words} słow.")



txts = ["alice.txt", "guest.txt", "learning_python.txt", "ssij.txt"]

for txt in txts:
    path = Path(txt)
    count_words(path)
    