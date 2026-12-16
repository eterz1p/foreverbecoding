from pathlib import Path
import json

users = {
  "eterz1p" : {
    "haslo" : "admin123"
  },
  "monika" : {
    "haslo" : "superduper"
  },
  "lukasz" : {
    "haslo" : "lll24523"
  }
}

path = Path('users.json')
path.write_text(json.dumps(users))