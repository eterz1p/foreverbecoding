glossary = {
    'variable': 'name that refers to a value stored in memory',
    'list': 'data structure used to store an ordered collection of items',
    'tuple': 'A tuple is an ordered, immutable collection in Python, used to store fixed data that cannot be modified after creation.',
    'dictionary': 'A dictionary in Python stores key-value pairs for quick data retrieval by unique keys.',
    'for loop': 'A for loop in Python iterates over a sequence (like a list, tuple, or range) and executes a block of code for each item.',
    'set': 'A set in Python is an unordered collection of unique elements, meaning it cannot contain duplicates',
    'if, else chain': 'An if-else chain is a series of conditions where only the first True block runs, with else as a default.'
}
for key, value in glossary.items():
    print(f"{key.title()}:\n{value.capitalize()}\n")