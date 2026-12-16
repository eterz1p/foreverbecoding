from pathlib import Path
import json

path = Path('username.json')
zawartosc = path.read_text()
username = json.loads(zawartosc)

print(f"Welcome back {username}!")