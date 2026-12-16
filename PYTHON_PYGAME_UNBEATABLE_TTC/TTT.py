import pygame
import pygame_gui
from copy import deepcopy
from math import inf as infinity
from random import choice

WINDOW_WIDTH = 300
WINDOW_HEIGHT = 300
FRAMERATE = 120

CELL_SIZE = 100
GRID_SIZE = 3

X_PLAYER = 1
O_PLAYER = -1

HIGHLIGHT_COLOR = 'grey35'
BOARD_COLOR = 'grey21'
GRID_LINES_COLOR = 'aquamarine4'
SCRATCH_COLOR = 'aquamarine4'
X_COLOR = '#DAA520'
O_COLOR = '#778899'

class Cell:
    def __init__(self):
        self.highlight = False
        self.occupied = False

class BoardRules:
    """ Class for handling game board and rules """
    def __init__(self):

        self.board = [[0 for _ in range(GRID_SIZE)] for _ in range(GRID_SIZE)]

    def clear(self):
        return [[0 for _ in range(GRID_SIZE)] for _ in range(GRID_SIZE)]

    def winning_sets(self, player, board):
        win_sets = [
            [board[0][0], board[0][1], board[0][2]],
            [board[1][0], board[1][1], board[1][2]],
            [board[2][0], board[2][1], board[2][2]],
            [board[0][0], board[1][0], board[2][0]],
            [board[0][1], board[1][1], board[2][1]],
            [board[0][2], board[1][2], board[2][2]],
            [board[0][0], board[1][1], board[2][2]],
            [board[0][2], board[1][1], board[2][0]],
        ]
        if [player, player, player] in win_sets:
            index = win_sets.index([player, player, player])
            return True, index
        else:
            return False
        
    def game_over(self, board):
        return self.winning_sets(X_PLAYER, board) or self.winning_sets(O_PLAYER, board)
    
    def draw(self, board):
        if not self.valid_moves(board) and not self.game_over(board):
            return True
        else:
            return False

    def place_move(self, board, move, player):
        if not move:
            return
        row, col = move
        if (row, col) in self.valid_moves(board):
            board[row][col] = player
            return True

    def terminal_state(self, board):
        return self.game_over(board) or self.draw(board)

    def evaluate_state(self, board):
        if self.winning_sets(X_PLAYER, board):
            score = +1
        elif self.winning_sets(O_PLAYER, board):
            score = -1
        else:
            score = 0
        return score

    def valid_moves(self, board):
        valid_moves = []
        for x, row in enumerate(board):
            for y, place in enumerate(row):
                if board[x][y] == 0:
                    valid_moves.append((x, y))
        return valid_moves

class Render:
    """ Class for handling visual stuff """
    def __init__(self):
        
        self.cells = [[Cell() for _ in range(GRID_SIZE)] for _ in range(GRID_SIZE)]
        self.centers = {}
        self.x_offset = 40
        self.lines = self.create_line_points()

    def get_occupied_positions(self, board):
        occupied_positions = {}
        for row in range(len(board)):
            for col in range(len(board[row])):
                if board[row][col] != 0:
                    occupied_positions[f'{row}{col}'] = board[row][col]
        return occupied_positions
    
    def create_line_points(self, start=50, end=250, steps=3):
        lines = []
        step_size = (end - start) // (steps - 1)

        for i in range(steps):
            y = start + (i * step_size)
            lines.append([(start, y), (end, y)])

        for i in range(steps):
            x = start + (i * step_size)
            lines.append([(x, start), (x, end)])

        lines.append([(start, start), (end, end)])
        lines.append([(end, start), (start, end)])

        return lines
    
    def render_grid(self, screen):
        for iy, rowOfCells in enumerate(self.cells):
                for ix, Cell in enumerate(rowOfCells):
                    color = HIGHLIGHT_COLOR if Cell.highlight else BOARD_COLOR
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

    def render_winning_line(self, screen, index):
        x, y = self.lines[index]
        pygame.draw.line(screen, SCRATCH_COLOR, x, y, 30)

    def draw_shape(self, screen, shape_type, center):
        x, y = center
        if shape_type == 'X':
            pygame.draw.line(screen, X_COLOR, center, (x-self.x_offset,y-self.x_offset), 10)
            pygame.draw.line(screen, X_COLOR, center, (x+self.x_offset,y-self.x_offset), 10)
            pygame.draw.line(screen, X_COLOR, center, (x-self.x_offset,y+self.x_offset), 10)
            pygame.draw.line(screen, X_COLOR, center, (x+self.x_offset,y+self.x_offset), 10)
        elif shape_type == 'O':
            pygame.draw.circle(screen, O_COLOR, center, 45, 8)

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
        """ Checks if board spot is empty or occupied and changes the state of a cell """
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

    def minimax(self, board, depth: int, maximizingPlayer : bool):
        if self.board.game_over(board) or self.board.draw(board):
            score = self.board.evaluate_state(board)
            return score, None
        if depth == 0:
            score = self.board.evaluate_state(board)
            return score, None

        if maximizingPlayer:
            value = -infinity
            best_move = None
            moves = self.board.valid_moves(board)
            for move in moves:
                child = self.new_board_state(move, board, X_PLAYER)
                score, _ = self.minimax(child, depth-1, False)
                if score > value:
                    value = score
                    best_move = move
            return value, best_move
        else:
            value = infinity
            best_move = None
            moves = self.board.valid_moves(board)
            for move in moves:
                child = self.new_board_state(move, board, O_PLAYER)
                score, _ = self.minimax(child, depth-1, True)
                if score < value:
                    value = score
                    best_move = move
            return value, best_move

class Ui:
    def __init__(self):

        self.manager = pygame_gui.UIManager((WINDOW_WIDTH, WINDOW_HEIGHT), theme_path="button.json")

    def create_button(self, text: str, rectsize, center):
        button_rect = pygame.Rect(rectsize)
        button_rect.center = center
        button = pygame_gui.elements.UIButton(relative_rect=button_rect,
                                              text=f'{text}',
                                              manager= self.manager)
        return button
         
class Game:
    def __init__(self):

        # main init
        pygame.init()
        self.screen = pygame.display.set_mode((
            WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption('Unbeatable TicTacToe')
        self.clock = pygame.time.Clock()
        self.running = True

        self.board = BoardRules()
        self.render = Render()
        self.ai = Ai(self.board)
        self.ui = Ui()

        # buttons
        self.quit = self.ui.create_button('QUIT', rectsize=(0, 0, 100, 50), center=(150,250))
        self.pick_x = self.ui.create_button('Choose X', rectsize=(0, 0, 150, 50), center=(150,50))
        self.pick_o = self.ui.create_button('Choose O', rectsize=(0, 0, 150, 50), center=(150,150))
        self.menu_buttons = [self.quit, self.pick_x, self.pick_o]
        self.retry = self.ui.create_button('Retry', rectsize=(0, 0, 150, 50), center=(150,150))
        self.retry.visible = False

        self.game_state = 'choose_shape'

    def get_clicked_cell(self, pos):
        mouse_keys = pygame.mouse.get_just_pressed()
        if mouse_keys[0]:
            col = pos[0] // CELL_SIZE
            row = pos[1] // CELL_SIZE
            return row, col

    def play_screen(self, mouse_pos, picked_shape, player_turn, dt):

        comp_shape = -1 if picked_shape == 1 else 1
        isMaximizing = False if comp_shape == -1 else True

        # event loop
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                self.running = False
            if event.type == pygame_gui.UI_BUTTON_PRESSED:
                if event.ui_element == self.retry:
                    self.board.board = self.board.clear()
                    self.retry.visible = False
                    picked_shape = None
                    player_turn = None
                    self.game_state = 'choose_shape'
                    return player_turn
                
            self.ui.manager.process_events(event)

        # placing loop
        if player_turn and not self.board.terminal_state(self.board.board):
            placed = self.board.place_move(self.board.board, self.get_clicked_cell(mouse_pos), picked_shape)
            self.render.mouse_hoover_highlighter(mouse_pos)
            if placed:
                self.render.reset_highlight_state()
                player_turn = False
        if not player_turn:
            depth = len(self.board.valid_moves(self.board.board))
            if depth == 9:
                row = choice([0, 1, 2])
                col = choice([0, 1, 2])
                move = (row, col)
            else:
                score, move = self.ai.minimax(self.board.board, depth, isMaximizing)
            placed = self.board.place_move(self.board.board, move, comp_shape)
            if placed:
                player_turn = True
    
        # temp
        if self.board.terminal_state(self.board.board):
            self.retry.visible = True
            score = self.board.evaluate_state(self.board.board)
            if score == 1:
                print("X WON")
            elif score == -1:
                print("O WON")
            else:
                print("DRAW")

        # updates
        self.ui.manager.update(dt)
        self.render.refresh_board_occupancy(self.board.board)

        # drawing stuff
        self.screen.fill(GRID_LINES_COLOR)
        self.render.render_grid(self.screen)
        self.render.render_shapes(self.screen, self.board.board)

        # line rendering code
        if self.board.terminal_state(self.board.board) and not self.board.draw(self.board.board):
            player = self.board.evaluate_state(self.board.board)
            _, index = self.board.winning_sets(player, self.board.board)
            self.render.render_winning_line(self.screen, index)

        self.ui.manager.draw_ui(self.screen)

        pygame.display.update()

        return player_turn

    def pick_shape_screen(self, mouse_pos, dt):
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                self.running = False
            if event.type == pygame_gui.UI_BUTTON_PRESSED:
                if event.ui_element == self.quit:
                    self.running = False
                elif event.ui_element == self.pick_x:
                    picked_shape = X_PLAYER
                    self.game_state = 'play_screen'
                    for button in self.menu_buttons:
                        button.visible = False
                    return picked_shape, True # Bool for whose first
                elif event.ui_element == self.pick_o:
                    picked_shape = O_PLAYER
                    self.game_state = 'play_screen'
                    for button in self.menu_buttons:
                        button.visible = False
                    return picked_shape, False # Bool for whose first
                
            self.ui.manager.process_events(event)

        self.ui.manager.update(dt)
        self.screen.fill(GRID_LINES_COLOR)
        self.render.render_grid(self.screen)
        self.ui.manager.draw_ui(self.screen)
        pygame.display.update()

        return None, None
 
    def run(self):
        while self.running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FRAMERATE) / 1000

            if self.game_state == 'choose_shape':
                for button in self.menu_buttons:
                    button.visible = True
                picked_shape, player_turn = self.pick_shape_screen(mouse_pos, dt)
            elif self.game_state == 'play_screen':
                player_turn = self.play_screen(mouse_pos, picked_shape, player_turn, dt)

        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()