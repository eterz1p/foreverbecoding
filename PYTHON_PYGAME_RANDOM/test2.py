users = {
  "eterz1p" : {
    "haslo" : "admin123"
  },
  "eter zip" : {
    "haslo" : "eterzip543"
  },
  "eterzip" : {
    "haslo" : "eterzip123"
  }
}


items = []
items_2 = []
cosiek = []
cosiek_2 = []




for key, value in users.items():
    items.append(key)
    items_2.append(value)



for x in items_2:
    for k, v in x.items():
        cosiek.append(k)
        cosiek_2.append(v)

print(items)
print(cosiek)
print(cosiek_2)



print("Hello\a")



