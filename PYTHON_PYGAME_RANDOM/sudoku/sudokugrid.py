from typing import List, Optional

class SudokuCell:
    def __init__(self, number=0):
        
        self.number = number
        self.is_fixed = False
        self.selected = False

        # for solver, probably
        self.possible_numbers = set(range(1, 10))

    def change_number(self, new_number: int, is_fixed: bool):
        self.number = new_number

        if is_fixed: # if you populate the grid with initial values
            self.is_fixed = True
            self.possible_numbers = set()

    def select(self):
        self.selected = True

    def deselect(self):
        self.selected = False

    def unfix(self):
        self.is_fixed = False

    def reset(self):
        self.number = 0
        self.is_fixed = False
        self.selected = False
        self.possible_numbers = set(range(1, 10))

class SudokuGrid:
    def __init__(self, grid_file: Optional[List[List[int]]] = None):
        
        # initialize board with cells
        self.cell_board = [[SudokuCell() for _ in range(9)] for _ in range(9)]

        # if grid file given load this grid
        if grid_file:
            self.load_board(grid_file)

        # Create matrix number representation of cells
        self.number_matrix = self.board_to_2d_matrix_of_numbers()
    
    def board_to_2d_matrix_of_numbers(self):
        """ 'Extracts' a matrix of sudoku cells into matrix of numbers """
        return [[self.get_cell_number(row, col) for col in range(9)] for row in range(9)]
    
    def cell_select(self, row, col):
        self._deselect_cells()
        cell = self.cell_board[row][col]
        cell.select()

    def get_cell_number(self, row, col):
        return self.cell_board[row][col].number

    def load_board(self, grid_file: List[List[int]]):
        """ Populates the grid with given 2D matrix of numbers """

        self._reset_cells() # enables the numbers to be changed

        for row in range(9):
            for col in range(9):

                grid_file_number = grid_file[row][col]
                is_fixed = False if grid_file_number == 0 else True # if 0 (empty) enable changes

                self.set_number(row, col, new_number=grid_file_number, is_fixed=is_fixed)

    def set_number(self, row: int, col: int, new_number: int, is_fixed: bool = False):

        if row < 0 or row > 8 or col < 0 or col > 8:
            raise ValueError(f"Row and column must be between 0 and 8. Got row={row}, col={col}")
        
        cell = self.cell_board[row][col]

        if cell.is_fixed:
            print("You can't modify initial values")
            return

        cell.change_number(new_number, is_fixed)

    def delete_number(self, row: int, col: int):
        """ sets number as 0 wich is blank"""
        self.set_number(row, col, new_number=0)

    def _reset_cells(self):
        for row in range(9):
            for col in range(9):
                cell = self.cell_board[row][col]
                cell.reset()

    def _deselect_cells(self):
        for row in range(9):
            for col in range(9):
                cell = self.cell_board[row][col]
                cell.deselect()
