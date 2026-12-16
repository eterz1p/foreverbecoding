import numpy as np

dtype = [('tile', np.uint8), ('flag', np.bool)]
array = np.zeros((5, 5), dtype=dtype)



print(array)