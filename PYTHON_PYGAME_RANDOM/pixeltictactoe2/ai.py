from rules import Rules
from math import inf as infinity
from settings import X_PLAYER, O_PLAYER

class Ai:
    def __init__(self):

        self.rules = Rules()

    def set_move(self, board, move, player):
        if self.rules.valid_move(board, move):
            x, y = move
            board[x][y] = player

    def get_new_state(self, board, move, player):
        board_copy = board[:]
        self.set_move(board_copy, move, player)
        return board_copy

    def minimax(self, board, maximizingPlayer : bool):
        if self.rules.is_terminal_state(board):
            score = self.rules.evaluate(board)
            return score, None

        if maximizingPlayer:
            value = -infinity
            best_move = None
            moves = self.rules.possible_moves(board)
            for move in moves:
                child = self.get_new_state(board, move, X_PLAYER)
                score, _ = self.minimax(child, False)
                if score > value:
                    value = score
                    best_move = move
            return value, best_move
        else:
            value = infinity
            best_move = None
            moves = self.rules.possible_moves(board)
            for move in moves:
                child = self.get_new_state(board, move, O_PLAYER)
                score, _ = self.minimax(child, True)
                if score < value:
                    value = score
                    best_move = move
            return value, best_move


    