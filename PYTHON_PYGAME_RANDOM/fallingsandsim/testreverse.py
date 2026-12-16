# board = [[1, 2, 3],
#           [4, 5, 6],
#           [7, 8, 9],]


# for x in range(len(board) - 1, -1, -1):  # Reverse row indices
#     for y in range(len(board[x]) - 1, -1, -1):  # Reverse column indices
#         print(x, y)

import numpy as np


arraty = np.zeros((10, 10), dtype=np.uint8)

arraty[4][4] = 1

print(arraty)

copyarraty = arraty.copy()

arraty = copyarraty.copy()