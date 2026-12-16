class Checks:

    def _is_valid_position(self, array, row, col):
        return 0 <= row < len(array) and 0 <= col < len(array[0])
    
    def _check_position(self, array, row, col, deltarow, deltacol):
        new_row, new_col = row + deltarow, col + deltacol
        if self._is_valid_position(array, new_row, new_col):
            return array[new_row][new_col] == 0
        return False

    def _check_down(self, array, row, col):
        return self._check_position(array, row, col, 1, 0)
    
    def _check_down_left(self, array, row, col):
        return self._check_position(array, row, col, 1, -1)
    
    def _check_down_right(self, array, row, col):
        return self._check_position(array, row, col, 1, 1)

    def check_sand(self, array, row, col):
        return (
            self._check_down(array, row, col),
            self._check_down_left(array, row, col),
            self._check_down_right(array, row, col)
        )
        
