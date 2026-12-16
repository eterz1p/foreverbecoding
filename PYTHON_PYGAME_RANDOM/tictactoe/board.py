from math import inf as infinity

class TicTacToe:
    def __init__(self):

        self.board = [0 for i in range(9)]

        self.turn = []
        
        self.x = 1
        self.o = -1
        self.blank = 0

    def show_current_board(self):
        print(self.board)

    def check_move(self, spot):
        if not (0 <= spot < len(self.board)):
            return False
        if self.board[spot] == self.blank:
            return True
        return False
    
    def place_move(self, spot, current_player):
        if self.check_move(spot):
            self.board[spot] = current_player
            self.show_current_board()
        else:
            print("Invalid move! Spot is either taken or out of bounds.")
    
    # def current_player(self):
    #     if self.current is None:
    #         self.current = self.x
    #     else:
    #         self.current = self.o if self.current == self.x else self.x
    #     return self.current
    
    def current_player(self):
        if len(self.turn) == 0:
            current_player = self.x
        elif self.turn[-1] == self.x:
            current_player = self.o
        elif self.turn[-1] == self.o:
            current_player = self.x
        return current_player

    def possible_moves(self, board):
        possible_moves = []
        for index, spot in enumerate(board):
            if spot == 0:
                possible_moves.append(index)
        return possible_moves

    def check_created_row(self, row):
        return 0 not in row and len(set(row)) == 1

    def check_row(self, board):
        for x in range(0,9,3):
            row = [0 for i in range(3)]
            for i in range(3):
                if board[i+x] == 0:
                    break
                row[i] = board[i+x]
            if self.check_created_row(row):
                return True, row[0]
        return False       

    def check_column(self, board):
        for i in range(3):
            row = [0 for i in range(3)]
            for index, column in enumerate(range(0,9,3)):
                if board[column+i] == 0:
                    break
                row[index] = board[column+i]
            if self.check_created_row(row):
                return True, row[0]
        return False

    def check_diagonal(self, board):
        for x in range(0, 4, 2):
            row = [0 for i in range(3)]
            for index, i in enumerate(range(0, 12, 4)):
                board_place = 4 if i == 4 else abs(i-x)
                if board[board_place] == 0:
                    break
                row[index] = board[board_place]
            if self.check_created_row(row):
                return True, row[0]
        return False
    
    def draw(self, board):
        if not self.check_row(board) and not self.check_column(board) and not self.check_diagonal(board) and 0 not in board:
            return True
        return False
    
    def terminal_state(self, board):
        if self.check_row(board) or self.check_column(board) or self.check_diagonal(board) or self.draw(board):
            return True
        return False
    
    def terminal_state_value(self, board):
        if self.check_row(board):
            value = self.check_row(board)[1]
        elif self.check_column(board):
            value = self.check_column(board)[1]
        elif self.check_diagonal(board):
            value = self.check_diagonal(board)[1]
        elif self.draw(board):
            value = 0
        return value
    
    def result_of_action(self, move, board, player):
        board[move] = player
        self.turn.append(player)
        return board
                 
        
ttt = TicTacToe()

if ttt.check_row(ttt.board):
    print("Wygrana w rzędzie")
if ttt.check_column(ttt.board):
    print("wygrana w kolumnie")
if ttt.check_diagonal(ttt.board):
    print("Wygrana na ukos")
if ttt.draw(ttt.board):
    print("REMIS")













