import pygame
import math
from sudokugrid import *
from displaygrid import Display

WINDOW_WIDTH = 1200
WINDOW_HEIGHT = 800

FPS = 144

DISPLAY_CELL_SIZE = 50

EXAMPLE_BOARD = [[0, 0, 0, 2, 6, 0, 7, 0, 1],
                 [6, 8, 0, 0, 7, 0, 0, 9, 0],
                 [1, 9, 0, 0, 0, 4, 5, 0, 0],
                 [8, 2, 0, 1, 0, 0, 0, 4, 0],
                 [0, 0, 4, 6, 0, 2, 9, 0, 0],
                 [0, 5, 0, 0, 0, 3, 0, 2, 8],
                 [0, 0, 9, 3, 0, 0, 0, 7, 4],
                 [0, 4, 0, 0, 5, 0, 0, 3, 6],
                 [7, 0, 3, 0, 1, 8, 0, 0, 0]]

class Sudoku:
    def __init__(self):

        self._pygame_init()

        self.backed_grid = SudokuGrid(grid_file=EXAMPLE_BOARD)
        self.display_grid = Display(cell_size=DISPLAY_CELL_SIZE)

    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        pygame.display.set_caption('Sudoku')

    def get_clicked_cell(self, mouse_pos):
        col = math.floor(mouse_pos[0] / DISPLAY_CELL_SIZE)
        row = math.floor(mouse_pos[1] / DISPLAY_CELL_SIZE)
        return row, col

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            print(mouse_pos)
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    pass

            self.window.fill('grey18')
            self.display_grid.blit_board(self.window, dest=(100, 40))
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Sudoku()
    game.run()
        