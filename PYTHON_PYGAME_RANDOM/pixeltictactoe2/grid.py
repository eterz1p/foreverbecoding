from settings import *

class Grid:
    def __init__(self):
        
        self.grid_rects = {}
        self.grid_rects_centers = {}
        self.highlight_rects = {}

    def create_grid_rects(self):
        start_point = 0
        for x in range(WINDOW_WIDTH // GRID_SIZE):
            for y in range(WINDOW_HEIGHT // GRID_SIZE):
                coord = f'{x}{y}'
                rect = pygame.rect.FRect((start_point + (y * GRID_SIZE),
                start_point + (x * GRID_SIZE), GRID_SIZE, GRID_SIZE))
                self.grid_rects[coord] = rect

    def create_highlight_rects(self):
        for coord, rect in self.grid_rects.items():
            x, y = rect.topleft
            x, y = (x + GRID_WIDTH), (y + GRID_WIDTH)
            highlight_rect = pygame.rect.FRect(x, y, GRID_SIZE - (GRID_WIDTH*2), GRID_SIZE - (GRID_WIDTH*2))
            self.highlight_rects[coord] = highlight_rect

    def create_grid_rects_centers(self):
        for coord, rect in self.grid_rects.items():
            x, y = rect.center
            self.grid_rects_centers[coord] = x, y
            
    def draw_grid(self, screen, grid_rects):
        for rect in grid_rects.values():
            pygame.draw.rect(screen, GRID_COLOR, rect, GRID_WIDTH)

