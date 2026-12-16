import pygame
from perlin_noise import PerlinNoise
from random import randint

WINDOW_WIDTH = 600 * 2
WINDOW_HEIGHT = 400 * 2

FPS = 144
MAPCELL_SIZE = 2

class MapCell:
    def __init__(self, noise_value):   

        self.clicked = False
        self.noise_value = self._normalize_noise(noise_value, 0, 1)

        if self.noise_value >= 0.8:
            self.color = 'black'
        elif self.noise_value >= 0.7:
            self.color = 'red'
        elif self.noise_value >= 0.6:
            self.color = 'tomato4'
        elif self.noise_value >= 0.5:
            self.color = 'orange'
        elif self.noise_value >= 0.4:
            self.color = 'chartreuse4'
        else:
            self.color = 'chartreuse1'

    def _normalize_noise(self, noise_value, target_min, target_max):
        normalized = (noise_value + 1) / 2  # Normalize to 0-1 range
        normalized *= 1
        return normalized * (target_max - target_min) + target_min
        
class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

        self.noise1 = PerlinNoise(octaves=4, seed=randint(0, 99999))
        self.noise2 = PerlinNoise(octaves=8, seed=randint(0, 99999))

        # self.test_noise = [[self.noise([(col/WINDOW_HEIGHT)*10, (row/WINDOW_WIDTH)*10]) for col in range(WINDOW_WIDTH//MAPCELL_SIZE)] for row in range(WINDOW_HEIGHT//MAPCELL_SIZE)]
        self.scale_up = 5

        self.test_noise = [[
            self.noise1([(col/WINDOW_HEIGHT) * self.scale_up, (row/WINDOW_WIDTH) * self.scale_up]) +     # Base terrain
            self.noise2([(col/WINDOW_HEIGHT) * self.scale_up, (row/WINDOW_WIDTH) * self.scale_up])       # Detail layer
            for col in range(WINDOW_WIDTH//MAPCELL_SIZE)]
            for row in range(WINDOW_HEIGHT//MAPCELL_SIZE)]

        self.cells = [[MapCell(noise_value=self.test_noise[row][col]) for col, _ in enumerate(range(WINDOW_WIDTH//MAPCELL_SIZE))] for row, _ in enumerate(range(WINDOW_HEIGHT//MAPCELL_SIZE))]

    def draw_map(self):
        for row, rowOfCells in enumerate(self.cells):
            for col, cell in enumerate(rowOfCells):
                pygame.draw.rect(self.window, cell.color, ((col * MAPCELL_SIZE), (row * MAPCELL_SIZE), MAPCELL_SIZE, MAPCELL_SIZE))

    def get_clicked_cell(self, mouse_pos):
        row = mouse_pos[1] // MAPCELL_SIZE
        col = mouse_pos[0] // MAPCELL_SIZE
        return row, col

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1 or event.type == pygame.KEYDOWN:
                    row, col = self.get_clicked_cell(mouse_pos)
                    print(self.cells[row][col].noise_value)

            self.window.fill('grey18')
            self.draw_map()
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
