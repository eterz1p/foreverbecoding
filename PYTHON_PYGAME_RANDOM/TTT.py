import pygame
from copy import deepcopy

WINDOW_WIDTH = 300
WINDOW_HEIGHT = 300
FRAMERATE = 120

CELL_SIZE = 100
GRID_SIZE = 3

X_PLAYER = 1
O_PLAYER = -1

class Cell:
    def __init__(self):
        self.highlight = False
        self.occupied = False

class BoardRules:
    """ Class for handling game board and rules """
    def __init__(self):

        self.board = [[0 for _ in range(GRID_SIZE)] for _ in range(GRID_SIZE)]
        # self.board = [[1, -1, 1],[-1, 1, 1],[-1, 1, 0]]

    def winning_sets(self, player):
        win_sets = [
            [self.board[0][0], self.board[0][1], self.board[0][2]],
            [self.board[1][0], self.board[1][1], self.board[1][2]],
            [self.board[2][0], self.board[2][1], self.board[2][2]],
            [self.board[0][0], self.board[1][0], self.board[2][0]],
            [self.board[0][1], self.board[1][1], self.board[2][1]],
            [self.board[0][2], self.board[1][2], self.board[2][2]],
            [self.board[0][0], self.board[1][1], self.board[2][2]],
            [self.board[0][2], self.board[1][1], self.board[2][0]],
        ]
        if [player, player, player] in win_sets:
            return True
        else:
            return False
        
    def game_over(self):
        return self.winning_sets(X_PLAYER) or self.winning_sets(O_PLAYER)
    
    def draw(self):
        if not self.valid_moves() and not self.game_over():
            return True
        else:
            return False

    def place_move(self, board, move, player):
        if not move:
            return
        row, col = move
        if (row, col) in self.valid_moves():
            board[row][col] = player

    def terminal_state(self):
        return self.game_over() or self.draw()

    def evaluate_state(self):
        if self.winning_sets(X_PLAYER):
            score = +1
        elif self.winning_sets(O_PLAYER):
            score = -1
        else:
            score = 0
        return score

    def valid_moves(self):
        valid_moves = []
        for x, row in enumerate(self.board):
            for y, place in enumerate(row):
                if self.board[x][y] == 0:
                    valid_moves.append((x, y))
        return valid_moves

class Render:
    """ Class for handling visual stuff """
    def __init__(self):
        
        self.cells = [[Cell() for _ in range(GRID_SIZE)] for _ in range(GRID_SIZE)]
        self.centers = {}
        self.x_offset = 40

    def get_occupied_positions(self, board):
        occupied_positions = {}
        for row in range(len(board)):
            for col in range(len(board[row])):
                if board[row][col] != 0:
                    occupied_positions[f'{row}{col}'] = board[row][col]
        return occupied_positions
    
    def render_grid(self, screen):
        for iy, rowOfCells in enumerate(self.cells):
                for ix, Cell in enumerate(rowOfCells):
                    color = 'paleturquoise2' if Cell.highlight else 'paleturquoise3'
                    rect = pygame.draw.rect(screen, color, (ix * CELL_SIZE+1, iy * CELL_SIZE+1, 98, 98))
                    self.create_rect_centers_dict(rect, iy, ix)

    def render_shapes(self, screen, board):
        for position, player in self.get_occupied_positions(board).items():
            center = self.centers.get(position)
            if center:
                if player == 1:
                    self.draw_shape(screen, 'X', center)
                elif player == -1:
                    self.draw_shape(screen, 'O', center)

    def draw_shape(self, screen, shape_type, center):
        x, y = center
        if shape_type == 'X':
            pygame.draw.line(screen, 'BLUE', center, (x-self.x_offset,y-self.x_offset), 10)
            pygame.draw.line(screen, 'BLUE', center, (x+self.x_offset,y-self.x_offset), 10)
            pygame.draw.line(screen, 'BLUE', center, (x-self.x_offset,y+self.x_offset), 10)
            pygame.draw.line(screen, 'BLUE', center, (x+self.x_offset,y+self.x_offset), 10)
        elif shape_type == 'O':
            pygame.draw.circle(screen, 'RED', center, 45, 8)

    def create_rect_centers_dict(self, rect, y, x):
        if len(self.centers) <= 8:
            self.centers[f'{y}{x}'] = rect.center

    def reset_highlight_state(self):
        for rowOfCells in self.cells:
            for Cell in rowOfCells:
                Cell.highlight = False

    def mouse_hoover_highlighter(self, mouse_pos):
        """ Updates cell highlight based on mouse position """
        self.reset_highlight_state()
        if not pygame.mouse.get_focused():
            return
        
        col = mouse_pos[0] // CELL_SIZE
        row = mouse_pos[1] // CELL_SIZE

        try:
            if not self.cells[row][col].occupied:
                self.cells[row][col].highlight = True
        except IndexError:
            pass

    def refresh_board_occupancy(self, board):
        """ Checks if board spot is empty and if not changes the state of a cell """
        for row in range(len(board)):
            for col in range(len(board[row])):
                if board[row][col] != 0:
                    self.cells[row][col].occupied = True
                else:
                    self.cells[row][col].occupied = False

class Ai:
    def __init__(self, board):
        self.board = board

    def new_board_state(self, move, board, player):
        new_board = deepcopy(board)
        self.board.place_move(new_board, move, player)
        return new_board

    def ai_turn(self):
        pass

    def minimax(self):
        pass

class Game:
    def __init__(self):

        # main init
        pygame.init()
        self.screen = pygame.display.set_mode((
            WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption('TicTacToe')
        self.clock = pygame.time.Clock()
        self.running = True

        self.board = BoardRules()
        self.render = Render()
        self.ai = Ai(self.board)

    def get_clicked_cell(self, pos):
        mouse_keys = pygame.mouse.get_just_pressed()
        if mouse_keys[0]:
            col = pos[0] // CELL_SIZE
            row = pos[1] // CELL_SIZE
            return row, col

    def run(self):
        while self.running:
            dt = self.clock.tick(FRAMERATE) / 1000
            mouse_pos = pygame.mouse.get_pos()
            # event loop
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False

            # temp
            self.board.place_move(self.board.board, self.get_clicked_cell(mouse_pos), 1)
            
            # updates
            self.render.refresh_board_occupancy(self.board.board)
            self.render.mouse_hoover_highlighter(mouse_pos)

            # drawing stuff
            self.screen.fill('black')
            self.render.render_grid(self.screen)
            self.render.render_shapes(self.screen, self.board.board)
            pygame.display.update()

        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run() 