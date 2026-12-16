
board = [[1, 0, 0],
         [0, 1, 0],
         [0, 0, 1],]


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
    
print(winning_combos(board, 1))