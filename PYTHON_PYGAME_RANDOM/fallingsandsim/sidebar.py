import pygame
import time

WINDOW_WIDTH = 1280
WINDOW_HEIGHT = 720

FPS = 60

class Hotbar:
    def __init__(self, window, first_cell_pos, cell_count=10,  cell_size=50, vertical=True):

        # Hotbar stuff

        self.window = window
        self.cell_count = cell_count
        self.cell_size = cell_size

        self.border_width = self.cell_size // 10
        self.border_inflation_scale = self.cell_size // 5
        self.gap = self.cell_size // 4

        self.bar_rects = []
        self.bar_borders = []

        self.cell_color = '#2C2F33'
        self.border_color = '#99AAB5'
        self.highlight_color = '#7289DA'

        self.current_cell = 0

        # Item stuff

        self.items = {}
        self.item_rect_dimension = self.cell_size // 2

        self.add_item(0, 'sand', 'yellow')
        self.add_item(1, 'water', 'blue')
        self.add_item(2, 'wall', 'grey')

        # Names reder stuff

        self.last_cell = None
        self.name_text = None
        self.name_text_rect = None
        self.font_size = 15
        self.font_distance_padding = 10
        self.fade_start_time = 0
        self.fade_duration = 1
        self.fade_out = True
        self.font = pygame.font.Font('font/Pixeled.TTF', self.font_size)
        self.font_color = 'white'

        # Creates Hotbar

        for i in range(cell_count):

            pos_x, pos_y = first_cell_pos

            if vertical:
                normal_rect = pygame.Rect(pos_x, pos_y + (i * (cell_size + self.gap)), cell_size, cell_size)
            else:
                normal_rect = pygame.Rect(pos_x + (i * (cell_size + self.gap)), pos_y, cell_size, cell_size)

            border_rect = normal_rect.inflate(self.border_inflation_scale, self.border_inflation_scale)
            self.bar_rects.append(normal_rect)
            self.bar_borders.append(border_rect)


    def change_cell(self, index):
        self.current_cell = index % self.cell_count
        return self.current_cell

    def get_clicked_cell(self, mouse_pos):
        for index, rect in enumerate(self.bar_rects):
            if rect.collidepoint(mouse_pos[0], mouse_pos[1]):
                return index

    def click_on_bar(self, mouse_pos):
        for rect in self.bar_rects:
            if rect.collidepoint(mouse_pos[0], mouse_pos[1]):
                return True
        return False
    
    def add_item(self, position, name, color):
        self.items[position] = {'name': name,
                                'color': color}
        
    def _name_fadeout(self, dt):
        alpha = self.name_text.get_alpha()
        self.fade_start_time += dt
        progress = self.fade_start_time / self.fade_duration
        alpha = max(0, 255 * (1 - progress))
        self.name_text.set_alpha(alpha)
        return alpha == 0
    
    def _create_text_and_position_rect(self):
        if self.current_cell != self.last_cell:
            self.fade_start_time = 0 
            name = self.items[self.current_cell]['name']
            self.name_text = self.font.render(name, True, self.font_color)
            self.name_text_rect = self.name_text.get_rect(center = self.bar_rects[self.current_cell].center)
            self.name_text_rect.right = self.bar_rects[self.current_cell].left - self.font_distance_padding
            self.last_cell = self.current_cell

    def _draw_name(self, dt):
        if self.current_cell in self.items and self.fade_out:
            self._create_text_and_position_rect()
            done = self._name_fadeout(dt)
            if not done:
                self.window.blit(self.name_text, self.name_text_rect)

    def _draw_items(self):
        for index, rect in enumerate(self.bar_rects):
            if index in self.items:
                pos_x, pos_y = rect.center
                color = self.items[index]['color']
                item_rect = pygame.Rect(0, 0, self.item_rect_dimension, self.item_rect_dimension)
                item_rect.center = pos_x, pos_y
                pygame.draw.rect(self.window, color, item_rect)

    def _draw_border_rects(self):
        for index, border_rect in enumerate(self.bar_borders):
            color = self.highlight_color if index == self.current_cell else self.border_color
            pygame.draw.rect(self.window, color, border_rect, self.border_width)

    def _draw_center_rects(self):
        for rect in self.bar_rects:
            pygame.draw.rect(self.window, self.cell_color, rect)

    def draw_hotbar(self, dt):
        self._draw_center_rects()
        self._draw_border_rects()
        if len(self.items) > 0:
            self._draw_items()
            self._draw_name(dt)
  
class Game:

    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        self.running = True

        self.hotbar = Hotbar(self.window, (1200, 50), vertical=True)
        self.hotbar_index = 0

    def run(self):
        while self.running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONUP and event.button == 1:
                    if self.hotbar.click_on_bar(mouse_pos):
                        self.hotbar_index = self.hotbar.change_cell(self.hotbar.get_clicked_cell(mouse_pos))
                if event.type == pygame.MOUSEWHEEL:
                    self.hotbar_index += 1 if event.y < 0 else -1
                    self.hotbar.change_cell(self.hotbar_index)

            # TEMP
            # print(self.hotbar.current_cell)

            self.window.fill('black')
            self.hotbar.draw_hotbar(dt)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()