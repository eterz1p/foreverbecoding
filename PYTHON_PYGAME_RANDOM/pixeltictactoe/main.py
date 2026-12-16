import pygame
from cells import CellState
from grid import Grid
from rules import Rules
from settings import *
import sprites

class Game:
    def __init__(self):
        pygame.init()

        self.display_surface = pygame.display.set_mode((
            WINDOW_WIDTH, WINDOW_HEIGHT))    
        pygame.display.set_caption('Pixel TicTacToe')

        self.running = True
        self.clock = pygame.time.Clock()

        self.all_sprites = pygame.sprite.Group()
        self.X_and_O = pygame.sprite.Group()

        self.grid = Grid(self)
        self.rules = Rules()
        self.cells = CellState()

        self.grid.create_grid()

        self.board = [[0 for x in range(3)] for x in range(3)]

        self.cells_dict = self.cells.create_cells(self.board)
        self.grid.create_test()
        print(self.grid.rect_list_test)

        self.X_PLAYER = +1
        self.O_PLAYER = -1

        self.change = True
        self.line_on_screen = False   
        
    def mouse_pos(self):
        pos = pygame.mouse.get_pos()
        return pos

    def iterate_board(self, board):
        for x in range(len(board)):
            for y in range(len(board[x])):
                yield x, y
    
    def rect_cord_returner(self):
        pass

    def square_highlight_off(self, board):
        for i in range(len(self.grid.rect_list)):
            if self.grid.rect_list[i][1] not in self.rules.possible_moves(board):
                self.grid.rect_list[i][2] = True

    def is_squared_occupied(self):
        for i in range(len(self.grid.rect_list)):
            if self.grid.rect_list[i][0].collidepoint(self.mouse_pos()) and not self.grid.rect_list[i][2]:
                return True
        return False
    
    def give_rect_pos(self):
        for i in range(len(self.grid.rect_list)):
            if self.grid.rect_list[i][0].collidepoint(self.mouse_pos()):
                return self.grid.rect_list[i][1]

    def place_move(self, board, move, player):
        row, col = move
        if self.rules.valid_move(board, move):
            board[row][col] = player

    def place_sprite_by_board_number(self, board):
        for x in range(len(board)):
            for y in range(len(board[x])):
                if board[x][y] == 1 and self.rules.places[(x, y)][1]:
                    pos = self.rules.places[(x, y)][0]
                    sprites.X(pos, (self.all_sprites, self.X_and_O))
                    self.rules.places[(x, y)][1] = False
                elif board[x][y] == -1 and self.rules.places[(x, y)][1]:
                    pos = self.rules.places[(x, y)][0]
                    sprites.O(pos, (self.all_sprites, self.X_and_O))
                    self.rules.places[(x, y)][1] = False

    def scratch_placement(self, win_state):
        for x in range(8):
            zsetowany = set(win_state[x][0])
            if len(zsetowany) == 1 and 0 not in zsetowany:
                return win_state[x][1], x
            
    def determine_scratch_orientation(self, position=None):
        if position is None:
            position = self.scratch_placement(self.rules.win_states(self.board))[1]

        if 0 <= position <= 2:
            print("horizontal")
            scratch_image_list = sprites.IC.load_multiple_sprites(21, 'images', 'scratch')
            return scratch_image_list
        elif 3 <= position <= 5:
            print("vertical")
            scratch_image_list = sprites.IC.load_multiple_sprites(21, 'images', 'scratch', 270, True)
            return scratch_image_list
        elif position == 6:
            print("diagonal-left")
            scratch_image_list = sprites.IC.load_multiple_sprites(21, 'images', 'scratch', 135, True, True)
            return scratch_image_list
        elif position == 7:
            print("diagonal-rigt")
            scratch_image_list = sprites.IC.load_multiple_sprites(21, 'images', 'scratch', -135, True, True)
            return scratch_image_list

    def run(self):
        while self.running:
            dt = self.clock.tick(FRAMERATE) / 1000
            # event loop
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONDOWN and self.is_squared_occupied() and not self.rules.terminal_state(self.board):
                    if self.change:
                        self.place_move(self.board, self.give_rect_pos(), self.X_PLAYER)
                    else:
                        self.place_move(self.board, self.give_rect_pos(), self.O_PLAYER)
                    self.change = not self.change
                                                 

            self.place_sprite_by_board_number(self.board)
            if self.rules.terminal_state(self.board) and not self.line_on_screen:
                sprites.Scratch(self.scratch_placement(self.rules.win_states(self.board))[0],
                                 self.determine_scratch_orientation(), self.all_sprites)
                self.line_on_screen = True

            # Drawing game
            self.display_surface.fill('paleturquoise3')
            self.grid.draw_grid()
            self.grid.highlight_grid(self.mouse_pos(), self.board)
            self.all_sprites.draw(self.display_surface)
            self.all_sprites.update(dt)
            pygame.display.update()

        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()