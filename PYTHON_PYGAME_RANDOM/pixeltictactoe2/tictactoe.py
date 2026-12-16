from math import inf as infinity
from random import choice

X_PLAYER = +1
O_PLAYER = -1
player = O_PLAYER

board = [0 for i in range(9)]

def show_current_board(board):
    print(board)

def check_created_row(row):
    return 0 not in row and len(set(row)) == 1

def check_row(board, player):
    for x in range(0,9,3):
        row = [0 for i in range(3)]
        for i in range(3):
            if board[i+x] == 0:
                break
            row[i] = board[i+x]
        if check_created_row(row) and player == row[0]:
            return True
    return False       

def check_column(board, player):
    for i in range(3):
        row = [0 for i in range(3)]
        for index, column in enumerate(range(0,9,3)):
            if board[column+i] == 0:
                break
            row[index] = board[column+i]
        if check_created_row(row) and player == row[0]:
            return True
    return False

def check_diagonal(board, player):
    for x in range(0, 4, 2):
        row = [0 for i in range(3)]
        for index, i in enumerate(range(0, 12, 4)):
            board_place = 4 if i == 4 else abs(i-x)
            if board[board_place] == 0:
                break
            row[index] = board[board_place]
        if check_created_row(row) and player == row[0]:
            return True
    return False

def wins(board, player):
    if check_row(board, player) or check_column(board, player) or check_diagonal(board, player):
        return True
    else:
        return False
    
def game_over(board):
    return wins(board, X_PLAYER) or wins(board, O_PLAYER)

def current_player(player):
    if player == X_PLAYER:
        player = O_PLAYER
    else:
        player = X_PLAYER
    return player

def evaluate(board):
    if wins(board, X_PLAYER):
        score = +1
    elif wins(board, O_PLAYER):
        score = -1
    else:
        score = 0
    return score

def possible_moves(board):
    possible_moves = []
    for index, spot in enumerate(board):
        if spot == 0:
            possible_moves.append(index)
    return possible_moves

def valid_move(move):
    if move in possible_moves(board):
        return True
    else:
        return False
    
def set_move(move, board, player):
    if valid_move(move):
        board[move] = player

def get_new_state(board, move, player):
    board_copy = board[:]
    set_move(move, board_copy, player)
    return board_copy

def draw(board):
    if not possible_moves(board) and not game_over(board):
        return True
    else:
        return False
    
def terminal(board):
    if draw(board) or game_over(board):
        return True
    else:
        return False
    
def minimax(board, depth, maximizingPlayer : bool):
    if game_over(board) or draw(board):
        score = evaluate(board)
        return score, None
    if depth == 0:
        return evaluate(board), None

    if maximizingPlayer:
        value = -infinity
        best_move = None
        moves = possible_moves(board)
        for move in moves:
            child = get_new_state(board, move, X_PLAYER)
            score, _ = minimax(child, depth-1, False)
            if score > value:
                value = score
                best_move = move
        return value, best_move
    else:
        value = infinity
        best_move = None
        moves = possible_moves(board)
        for move in moves:
            child = get_new_state(board, move, O_PLAYER)
            score, _ = minimax(child, depth-1, True)
            if score < value:
                value = score
                best_move = move
        return value, best_move
    

def x_ai(board, player):
    value, move = minimax(board, 9, True)
    if move is not None:
        set_move(move, board, player)

def o_ai(board, player):
    move = int(input("WYBIERZ RUCH DLA O"))
    set_move(move, board, player)

while not terminal(board):
    player = current_player(player)
    if player == X_PLAYER:
        x_ai(board, player)
    elif player == O_PLAYER:
        o_ai(board, player)
    print(board)

score = evaluate(board)
if score == +1:
    print("X Player WON")
elif score == -1:
    print("O player WON")
elif score == 0:
    print("REMIS")




















