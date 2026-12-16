import pygame

WINDOW_WIDTH = 1200
WINDOW_HEIGHT = 800
FPS = 120

class InfoDisplay:
    def __init__(self, position, font_size=20):

        self.position = position
        self.font_size = font_size
        self.surface = pygame.Surface((200, 300), pygame.SRCALPHA)

        self.background_color = (0, 0, 0, 120)
        self.font_color = (255, 255, 255, 255)

        self.font = pygame.font.Font('font/font.ttf', self.font_size)

    def _render_font(self, name, value):
        return self.font.render(text=f'{name}: {value}', antialias=True, color=self.font_color)



    def update_info(self, **name_value):
        return [
            self._render_font(name, value)
            for name, value in name_value.items()
        ]


    def show(self, window, **name_value):
        self.surface.fill(self.background_color)

        for surface, position in self.update_info(**name_value):
            self.surface.blit(surface, position)

        window.blit(self.surface, self.position)


    

class Game:

    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

        self.info_display = InfoDisplay(position=(100, 100))

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            current_fps = int(self.clock.get_fps())

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            self.window.fill('grey18')
            self.info_display.show(self.window, FPS=current_fps, POSITION=12)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        