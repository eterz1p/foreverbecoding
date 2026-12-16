import helper_functions as hf
from settings import *

class Rules:

    def win_states(self, board):
        win_state = [
            [board[0][0], board[0][1], board[0][2]],
            [board[1][0], board[1][1], board[1][2]],
            [board[2][0], board[2][1], board[2][2]],
            [board[0][0], board[1][0], board[2][0]],
            [board[0][1], board[1][1], board[2][1]],
            [board[0][2], board[1][2], board[2][2]],
            [board[0][0], board[1][1], board[2][2]],
            [board[0][2], board[1][1], board[2][0]],
        ]
        return win_state
    
    def get_winning_row_index(self, board):
        if self.game_over(board):
            win_state = self.win_states(board)
            for state in win_state:
                set_state = set(state)
                if len(set_state) == 1 and 0 not in set_state:
                    return win_state.index(state)
    
    def player_in_win_combos(self, board, player):
        win_state = self.win_states(board)
        if [player, player, player] in win_state:
            return True       
        else:
            return False

    def possible_moves(self, board):
        possible_moves = []
        for x, y in hf.iterate_board(board):
            if board[x][y] == 0:
                possible_moves.append([x, y])
        return possible_moves
    
    def valid_move(self, board, move):
        if move in self.possible_moves(board):
            return True
        else:
            return False
    
    def game_over(self, board):
        return self.player_in_win_combos(board, X_PLAYER) or self.player_in_win_combos(board, O_PLAYER)

    def is_terminal_state(self, board):
        if self.is_draw(board) or self.game_over(board):
            return True
        else:
            return False
    
    def is_draw(self, board):
        if not self.possible_moves(board) and not self.game_over(board):
            return True
        else:
            return False
        
    def evaluate(self, board):
        if self.player_in_win_combos(board, X_PLAYER):
            score = +1
        elif self.player_in_win_combos(board, O_PLAYER):
            score = -1
        else:
            score = 0
        return score
    

board = [[0,0,0],
         [0,0,0],
         [0,0,0],
         ]

r = Rules()
listoe = r.possible_moves(board)
for move in listoe:
    x, y = move
    print(x, y)


        



    


    