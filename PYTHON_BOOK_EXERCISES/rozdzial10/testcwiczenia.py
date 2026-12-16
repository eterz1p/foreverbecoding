from pathlib import Path

path = Path("romeo.txt")
romeo = path.read_text(encoding='utf-8')
print(romeo)
print(romeo.count("Romeo"))
