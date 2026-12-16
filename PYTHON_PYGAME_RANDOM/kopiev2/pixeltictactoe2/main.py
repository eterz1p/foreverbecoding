import pygame
from cells import CellState
from grid import Grid
from rules import Rules
from highlight import HighLight
from spriteplacer import SpritePlacer
from ai import Ai
from settings import WINDOW_HEIGHT, WINDOW_WIDTH, FRAMERATE, GRID_HIGHLIGHT_COLOR, X_PLAYER, O_PLAYER
import helper_functions as hf

class Game:
    def __init__(self):

        # main init
        pygame.init()
        self.screen = pygame.display.set_mode((
            WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption('Pixel TicTacToe')
        self.clock = pygame.time.Clock()
        self.running = True

        # create game board
        self.board = [[0 for x in range(3)] for x in range(3)]

        # create object from imported class
        self.grid = Grid()
        self.cell = CellState()
        self.highlight = HighLight()
        self.sprite_placer = SpritePlacer()
        self.rules = Rules()
        self.ai = Ai()

        # sprite groups
        self.all_sprites = pygame.sprite.Group()

        # stuff
        self.grid.create_grid_rects()
        self.grid.create_grid_rects_centers()
        self.grid.create_highlight_rects()
        self.cells = self.cell.create_cells(self.board)

        # temp
        self.change = True

    def place_move(self, board, cells, grid_rects, pos, player):
        for x, y in hf.iterate_board(board):
            if grid_rects[f'{x}{y}'].collidepoint(pos) and not cells[f'{x}{y}'].occupied:
                board[x][y] = player
                cells[f'{x}{y}'].set_player(player)

    def block_placement(self, board, cells):
        if self.rules.is_terminal_state(board):
            self.cell.block_squares(cells)

    def run(self):
        while self.running:
            dt = self.clock.tick(FRAMERATE) / 1000

            # event loop
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONDOWN:
                    if self.change:
                        self.place_move(self.board, self.cells, self.grid.grid_rects, hf.mouse_pos(), X_PLAYER)
                    else:
                        self.place_move(self.board, self.cells, self.grid.grid_rects, hf.mouse_pos(), O_PLAYER)
                    self.change = not self.change
                if event.type == pygame.KEYDOWN:
                    print("DOWN")
                    self.ai.set_move(self.board, [0,0], -1)

            # temp
            # print(self.grid.grid_rects_centers)
            print(self.board)
            # print(self.cells['00'])
            # print(self.rules.is_terminal_state(self.board))
            print(self.rules.evaluate(self.board))

            # updates and actions
            self.block_placement(self.board, self.cells)
            self.highlight.grid_highlight_switcher(self.grid.grid_rects, self.cells, hf.mouse_pos())
            self.sprite_placer.place_sprite_by_board_number(self.board, self.cells, self.grid.grid_rects_centers, self.all_sprites)
            self.sprite_placer.place_scratch(self.board, self.rules.get_winning_row_index(self.board), self.all_sprites)
            self.all_sprites.update(dt)

            # drawing stuff
            self.screen.fill('paleturquoise3')
            self.grid.draw_grid(self.screen, self.grid.grid_rects)
            self.all_sprites.draw(self.screen)
            self.highlight.grid_highlight_drawer(self.screen, self.cells, self.grid.highlight_rects, GRID_HIGHLIGHT_COLOR)
            pygame.display.update()

        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()





        
