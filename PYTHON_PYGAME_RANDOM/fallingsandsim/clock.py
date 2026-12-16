import pygame

WINDOW_WIDTH = 300
WINDOW_HEIGHT = 400

FPS = 120

class Button:
    def __init__(self, font, text, bg_color, txt_color, hl_color, center_pos):
        
        self.font = font
        self.text = text
        self.center_pos = center_pos
        self.border_line_width = 5

        # Colors
        self.bg_color = bg_color
        self.txt_color = txt_color
        self.hl_color = hl_color

    def draw_button(self, mouse_pos, window):
        self.button = self.font.render(self.text, True, self.txt_color, self.bg_color)
        self.button_rect = self.button.get_rect(center = self.center_pos)
        points = self._get_border_lines()
        pygame.draw.lines(window, 'black', True, points, self.border_line_width)
        self._hoover_highlight(mouse_pos, points, window)
        window.blit(self.button, self.button_rect)

    def move_button(self):
        self.center_pos = (50, 50)

    def change_text(self, text):
        self.text = text

    def _hoover_highlight(self, mouse_pos, points, window):
        if self.button_rect.collidepoint(mouse_pos[0], mouse_pos[1]):
            pygame.draw.lines(window, 'white', True, points, self.border_line_width)

    def _get_border_lines(self):
        """ Unpacks 4 corners of the button into separate points"""
        tl_point, tr_point = self.button_rect.topleft, self.button_rect.topright, 
        br_point, bl_point = self.button_rect.bottomright, self.button_rect.bottomleft

        tl_point_x, tl_point_y = tl_point
        tr_point_x, tr_point_y = tr_point
        br_point_x, br_point_y = br_point
        bl_point_x, bl_point_y = bl_point

        points = [(tl_point_x, tl_point_y),
                  (tr_point_x, tr_point_y),
                  (br_point_x, br_point_y),
                  (bl_point_x, bl_point_y)]
        
        return points

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        self.running = True

        self.font = pygame.font.Font('font/DS-DIGIT.TTF', 30)
        self.button_reset = Button(self.font, 'expert', '#004D40', '#E0E0E0', '#004D40', (100, 100))
        self.button_difficulty = Button(self.font, 'reset', '#004D40', '#E0E0E0', '#004D40', (100, 150))

    def run(self):
        while self.running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONUP and event.button == 1:
                    if self.button_reset.button_rect.collidepoint(mouse_pos):
                        print("ESSA")
                    elif self.button_difficulty.button_rect.collidepoint(mouse_pos):
                        self.button_difficulty.change_text('lolek')
                        print("RESET")

            self.window.fill('#222831')
            self.button_reset.draw_button(mouse_pos, self.window)
            self.button_difficulty.draw_button(mouse_pos, self.window)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        