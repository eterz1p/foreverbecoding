from dataclasses import dataclass

@dataclass
class CellState:
    x: bool = False
    o: bool = False
    occupied: bool = False
    highlight: bool = False
    has_sprite: bool = False

    def set_player(self, player):
        self.occupied = True
        if player > 0:
            self.x = True
        else:
            self.o = True

    def reset_state(self):
        self.x = False
        self.o = False
        self.occupied = False
        self.highlight = False
        self.has_sprite = False

    def block_squares_changer(self):
        self.occupied = True

    def block_squares(self, cells):
        for cell in cells.values():
            cell.occupied = True

    def create_cells(self, board):
        cells = {}
        for x in range(len(board)):
            for y in range(len(board[x])):
                cell_name = f'{x}{y}'
                cells[cell_name] = CellState()
        return cells

        