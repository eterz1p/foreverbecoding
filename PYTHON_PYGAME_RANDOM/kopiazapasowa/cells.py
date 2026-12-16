from dataclasses import dataclass

@dataclass
class CellState:
    x: bool = False
    o: bool = False
    occupied: bool = False
    highlight: bool = True

    def set_x(self):
        self.x = True
        if self.x:
            self.occupied = True
            self.highlight = False

    def set_o(self):
        self.o = True
        if self.o:
            self.occupied = True
            self.highlight = False

    def reset_state(self):
        self.x = False
        self.o = False
        self.occupied = False
        self.highlight = True

    def create_cells(self, board):
        cells = {}
        for x in range(len(board)):
            for y in range(len(board[x])):
                cell_name = f'{x}{y}'
                cells[cell_name] = CellState()
        return cells
    