import pygame
import numpy as np

WINDOW_WIDTH = 1280
WINDOW_HEIGHT = 720

ROWS = 100
COLS = 100

PIXEL_SIZE = 10
SAND = 1
BLANK = 0

FPS = 60

class Main:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        self.running = True

        self.array = np.zeros((20, 20), dtype=np.uint8)

    def draw_cells(self):
        for x, row in enumerate(self.array):
            for y, cell in enumerate(row):
                    color = 'black' if cell == BLANK else 'yellow'
                    rect = pygame.rect.Rect((y*PIXEL_SIZE),(x*PIXEL_SIZE), PIXEL_SIZE, PIXEL_SIZE)
                    pygame.draw.rect(self.window, color, rect)

    def get_clicked_cell(self, mouse_pos):
        col = mouse_pos[0] // PIXEL_SIZE
        row = mouse_pos[1] // PIXEL_SIZE
        return row, col
    
    def reverse_cells(self):
        for x in range(len(self.array) - 1, -1, -1):  # Reverse row indices
            for y in range(len(self.array[x]) - 1, -1, -1):  # Reverse column indices
                print(self.array[x][y])
    
    def check_down(self, row, col):
        return self.array[row+1][col] == 0

    def check_down_left(self, row, col):
        return self.array[row+1][col-1] == 0

    def check_down_right(self, row, col):
        return self.array[row+1][col+1] == 0
    
    def place_particle(self, row, col, particle):
        self.array[row][col] = particle
        self.array[row+1][col+1] = particle
        self.array[row-1][col-1] = particle
        self.array[row+1][col-1] = particle
        self.array[row-1][col+1] = particle
        

    def remove_particle(self, row, col, particle):
        pass

    def update_sand(self, row, col, particle):
        pass

    def update_board(self):
        for x, row in enumerate(self.array):
            for y, cell in enumerate(row):
                pass
    
    def update(self):
        new_board = self.array.copy()
        pass
    
    def run(self):
        while self.running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONDOWN:
                    row, col = self.get_clicked_cell(mouse_pos)
                    self.place_particle(row, col, SAND)
                    print(row, col)
                    print(self.array)
                if event.type == pygame.KEYDOWN:
                    print(self.check_down(0, 1))
                    print(self.check_down_left(0, 1))
                    print(self.check_down_right(0, 1))

            
            self.reverse_cells()
        
            self.window.fill('grey18')
            self.draw_cells()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Main()
    game.run()
        
