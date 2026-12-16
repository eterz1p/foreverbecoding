# Let's say this is our big bag of marbles (numbers 1-100)
big_list = list(range(1, 101))

# We want to process them in chunks of 10
chunk_size = 10

# Getting chunks using a simple loop
for i in range(0, len(big_list), chunk_size):
    chunk = big_list[i:i + chunk_size]
    print(f"Processing chunk: {chunk}")


costam = [[0 for _ in range(100)] for _ in range(100)]
print(costam)