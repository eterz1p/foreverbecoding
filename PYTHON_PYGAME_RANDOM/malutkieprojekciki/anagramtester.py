slowo_1 = 'elbow'
slowo_2 = 'below'
slowo_1_list = list(slowo_1)
slowo_2_list = list(slowo_2)
a = sorted(slowo_1_list)
b = sorted(slowo_2_list)
if a == b:
    print("Those words are anagrams!")
else:
    print("Those words aren't anagrams!")
