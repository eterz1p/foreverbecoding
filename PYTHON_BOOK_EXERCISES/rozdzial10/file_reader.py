from pathlib import Path

path = Path("pi_million_digits.txt")
contents = path.read_text().rstrip()

pi_string = ''

for line in contents.splitlines():
    pi_string += line.lstrip()

birthday = input("Is your birthday in pi? 14/10/97 :")
if birthday in pi_string:
    print("yes it is")
else:
    print("sadly no")




