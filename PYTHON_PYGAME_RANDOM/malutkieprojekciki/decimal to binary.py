decimal = 13123123
binary = []
if decimal == 0:
    print("0")
else:
    while decimal > 0:
        x = decimal % 2
        binary.append(x)
        decimal = decimal // 2
    binary.reverse()
    binary_str = ''.join(map(str, binary))
    print(binary_str)


    

    