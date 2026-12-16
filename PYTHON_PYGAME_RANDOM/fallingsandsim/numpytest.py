import numpy as np

rows, cols = 3, 3

# numpy_array = np.zeros((rows, cols), dtype=np.uint8)

# numpy_array[500][500] = 1


# print(numpy_array[500][500])

# for row, rowofcell in enumerate(numpy_array):
#     for col, space in enumerate(rowofcell):
#         if space == 1:
#             print(row, col)
#             numpy_array[row][col] = 10




# print(numpy_array[500][500])

class Cell:
    def __init__(self):
        self.blank = True
        self.gravity = True


numpy_matrix = np.array([[Cell() for _ in range(rows)] for _ in range(cols)], dtype=object)

