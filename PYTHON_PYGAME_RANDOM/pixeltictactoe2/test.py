



def win_states(board):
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

def winning_combos(board, player):
    win_state = win_states(board)
    if [player, player, player] in win_state:
        return True       
    else:
        return False
    
board = [[1, 0, 0],
         [0, 1, 0],
         [0, 0, 1],]

board_copy = []

def f(board, board_copy):
    if board_copy != board:
        new_copy = board[:]
        return True, new_copy
    return False, board_copy

print(f(board, board_copy)[1])






