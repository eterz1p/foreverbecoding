class Rules():
    def __init__(self):
        
        self.places = {(0, 0): [(50.0, 50.0), True],
                       (0, 1): [(150.0, 50.0), True],
                       (0, 2): [(250.0, 50.0), True],
                       (1, 0): [(50.0, 150.0), True],
                       (1, 1): [(150.0, 150.0), True],
                       (1, 2): [(250.0, 150.0), True],
                       (2, 0): [(50.0, 250.0), True],
                       (2, 1): [(150.0, 250.0), True],
                       (2, 2): [(250.0, 250.0), True],
                      }
        
    def show_board(self, board):
        print(board)

    def win_states(self,board):
        win_state = {
       0: [[board[0][0], board[0][1], board[0][2]], (150.0, 50.0)],
       1: [[board[1][0], board[1][1], board[1][2]], (150.0, 150.0)],
       2: [[board[2][0], board[2][1], board[2][2]], (150.0, 250.0)],
       3: [[board[0][0], board[1][0], board[2][0]], (50.0, 150.0)],
       4: [[board[0][1], board[1][1], board[2][1]], (150.0, 150.0)],
       5: [[board[0][2], board[1][2], board[2][2]], (250.0, 150.0)],
       6: [[board[0][0], board[1][1], board[2][2]], (150.0, 150.0)],
       7: [[board[0][2], board[1][1], board[2][0]], (150.0, 150.0)],
     }  
        return win_state
    
    def winning_combos(self, board, player):
        win_state = self.win_states(board)
        for x in range(8):
            if [player, player, player] == win_state[x][0]:
                return True
        else:
            return False
        
    def game_over(self, board):
        return self.winning_combos(board, 1)or self.winning_combos(board, -1)
    
    def possible_moves(self, board):
        possible_moves = []
        for x in range(len(board)):
            for y in range(len(board[x])):
                if board[x][y] == 0:
                    possible_moves.append([x, y])
        return possible_moves
    
    def terminal_state(self, board):
        if self.game_over(board) or not self.possible_moves(board):
            return True
        else:
            return False
        
    def valid_move(self, board, move):
        if move in self.possible_moves(board):
            return True
        else:
            return False
        
    def place_move(self, board, move, player):
        row, col = move
        if self.valid_move(board, move):
            board[row][col] = player