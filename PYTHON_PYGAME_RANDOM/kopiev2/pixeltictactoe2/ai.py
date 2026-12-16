from rules import Rules

class Ai:
    def __init__(self):

        self.rules = Rules()

    def set_move(self, board, move, player):
        if self.rules.valid_move(board, move):
            x, y = move
            board[x][y] = player

    def minimax(self):
        pass


    