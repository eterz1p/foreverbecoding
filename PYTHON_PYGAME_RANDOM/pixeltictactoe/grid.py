from settings import *

class Grid():
    def __init__(self, game):

        self.game = game

        self.start_point = 0
        self.grid_size = GRID_SIZE
        self.grid_width = 2
        self.color = 'black'
        self.highlight_color = 'paleturquoise2'
        self.rect_list = []

        self.rect_list_test = []
        
    def create_test(self):
        for x in range(WINDOW_WIDTH // GRID_SIZE):
            for y in range(WINDOW_HEIGHT // GRID_SIZE):
                rect = pygame.rect.FRect((self.start_point + (y * GRID_SIZE), self.start_point + (x * GRID_SIZE), GRID_SIZE, GRID_SIZE))
                self.rect_list_test.append([rect, f'{x}{y}'])

    def create_grid(self):
        for h in range(WINDOW_WIDTH // GRID_SIZE):
            for w in range(WINDOW_HEIGHT // GRID_SIZE):
                rect = pygame.rect.FRect((self.start_point + (w * GRID_SIZE), self.start_point + (h * GRID_SIZE), GRID_SIZE, GRID_SIZE))
                self.rect_list.append([rect, [h, w], False])
                
    def draw_grid(self):
        for rect, cords, bol in self.rect_list:
            pygame.draw.rect(self.game.display_surface, self.color, rect, self.grid_width)

    def highlight_grid(self, pos, board):
        if not self.game.rules.terminal_state(self.game.board):
            self.game.square_highlight_off(board)
            for rect, cords, bol in self.rect_list:
                if rect.collidepoint(pos) and not bol:
                    x, y = rect.topleft
                    x, y = (x + self.grid_width), (y + self.grid_width)
                    highlight_rect = pygame.rect.FRect(x, y, GRID_SIZE - (self.grid_width*2), GRID_SIZE - (self.grid_width*2))
                    pygame.draw.rect(self.game.display_surface, self.highlight_color, highlight_rect)