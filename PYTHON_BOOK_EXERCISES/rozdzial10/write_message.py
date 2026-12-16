from pathlib import Path

content = "I love programming!\n"
content += "I love creating games!\n"
content += "I love saving to text files"

path = Path("programming.txt")
path.write_text(content)
