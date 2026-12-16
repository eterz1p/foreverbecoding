from random import randint
from dataclasses import dataclass

def moves_dict(self):
        moves = {(50.0, 50.0): [0][0],
                 (150.0, 50.0): [0][1],
                 (250.0, 50.0): [0][2],
                 (50.0, 150.0): [1][0],
                 (150.0, 150.0): [1][1],
                 (250.0, 150.0): [1][2],
                 (50.0, 250.0): [2][0],
                 (150.0, 250.0): [2][1],
                 (250.0, 250.0): [2][2],
                 }   


places = {(0, 0): [(50.0, 50.0), True],
        (0, 1): [(150.0, 50.0), True],
        (0, 2): [(250.0, 50.0), True],
        (1, 0): [(50.0, 150.0), True],
        (1, 1): [(150.0, 150.0), True],
        (1, 2): [(250.0, 150.0), True],
        (2, 0): [(50.0, 250.0), True],
        (2, 1): [(150.0, 250.0), True],
        (2, 2): [(250.0, 250.0), True],
        }

(150.0, 50.0)
(150.0, 150.0)
(150.0, 250.0)






# places = {(0, 0): (50.0, 50.0),
#         (0, 1): (150.0, 50.0),
#         (0, 2): (250.0, 50.0),
#         (1, 0): (50.0, 150.0),
#         (1, 1): (150.0, 150.0),
#         (1, 2): (250.0, 150.0),
#         (2, 0): (50.0, 250.0),
#         (2, 1): (150.0, 250.0),
#         (2, 2): (250.0, 250.0),
#         }



def winning_combos(self, board, player):
        win_state = {
       1: [board[0][0], board[0][1], board[0][2]],
       2: [board[1][0], board[1][1], board[1][2]],
       3: [board[2][0], board[2][1], board[2][2]],
       4: [board[0][0], board[1][0], board[2][0]],
       5: [board[0][1], board[1][1], board[2][1]],
       6: [board[0][2], board[1][2], board[2][2]],
       7: [board[0][0], board[1][1], board[2][2]],
       8: [board[0][2], board[1][1], board[2][0]],}
        
board = [[0 for x in range(3)] for x in range(3)]


# win_state = {
#        0: [board[0][0], board[0][1], board[0][2]],
#        1: [board[1][0], board[1][1], board[1][2]],
#        2: [board[2][0], board[2][1], board[2][2]],
#        3: [board[0][0], board[1][0], board[2][0]],
#        4: [board[0][1], board[1][1], board[2][1]],
#        5: [board[0][2], board[1][2], board[2][2]],
#        6: [board[0][0], board[1][1], board[2][2]],
#        7: [board[0][2], board[1][1], board[2][0]],
#      }


(150.0, 50.0)
(150.0, 150.0)
(150.0, 250.0)






def winning_combos(board, player):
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

        for x in range(8):
            print(x)
            if [player, player, player] == win_state[x][0]:
                return True,  win_state[x][1]
        else:
            return False, None


def f(x):
    match x:
        case 'a':
            return 1
        case 'b':
            return 2
        case 'c':
            return 3
         
board = [[1, 0, 0],
         [0, 1, 0],
         [0, 0, 1],]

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
            

def scratch_placement(win_state):
    for x in range(8):
        zsetowany = set(win_state[x][0])
        if len(zsetowany) == 1 and 0 not in zsetowany:
            return win_state[x][1], x
        


board = [[0, 0, 0],
         [0, 1, 0],
         [0, 0, 0],]

empty_cell_state = {'x': False, 'o': False, 'occupied': False, 'highlight': True}

board_visual_state = {
       (0, 0): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (0, 1): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (0, 2): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (1, 0): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (1, 1): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (1, 2): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (2, 0): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (2, 1): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
       (2, 2): {'x': False, 'o': False, 'occupied': False, 'highlight': True},
    } 

def board_visual_update(board, board_visual_state, empty_cell_state):
    for x in range(len(board)):
        for y in range(len(board[x])): 
            if board[x][y] == 0:
                board_visual_state[x, y] = empty_cell_state
            elif board[x][y] == 1:
                board_visual_state[x, y]['x'] = True
                board_visual_state[x, y]['occupied'] = True
                board_visual_state[x, y]['highlight']= False  

board_visual_update(board, board_visual_state, empty_cell_state)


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

    def create_cells(self):
        cells = {}
        for x in range(len(board)):
            for y in range(len(board[x])):
                cell_name = f'{x}{y}'
                cells[cell_name] = CellState()
        return cells
    

board = [[1, -1, 1],
         [1, 1, -1],
         [-1, 1, 0],]


cell_class = CellState()
cells = cell_class.create_cells()

def iterate_board(board):
    for x in range(len(board)):
        for y in range(len(board[x])):
            yield x, y

def cell_updater(board):
    for x, y in iterate_board(board):
        if board[x][y] == 0:
            cells[f'{x}{y}'].reset_state()
        elif board[x][y] == 1:
            cells[f'{x}{y}'].set_x()
        elif board[x][y] == -1:
            cells[f'{x}{y}'].set_o()





            


            

