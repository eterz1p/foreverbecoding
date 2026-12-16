def countdown(num):
    """simple countdown"""
    print(num)
    if num == 0:
        return
    else:
        countdown(num-1)


countdown(100)


def find_pos(grid, value=0):
    for i in range(len(grid)):
        for j in range(len(list(i))):
            if list[i][j] == value:
                return (i, j)
