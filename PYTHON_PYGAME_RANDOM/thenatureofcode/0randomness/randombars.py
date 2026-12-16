import pygame
from random import randint, gauss

WINDOW_WIDTH = 1200
WINDOW_HEIGHT = 600

FPS = 144

class Bar:
    def __init__(self, x_pos, y_pos, color, index):
        
        self.x_pos = x_pos
        self.y_pos = y_pos
        self.color = color
        self.original_color = color
        self.index = index
        self.border_color = 'black'
        self.highest = False

        self.height = 0
        self.width = 60
        self.increment_amount = 1

        self.rect = pygame.rect.Rect(self.x_pos, self.y_pos, self.width, self.height)

    def draw(self, window):
        current_color = 'yellow' if self.highest else self.original_color
        pygame.draw.rect(window, current_color, self.rect)
        pygame.draw.rect(window, self.border_color, self.rect, 3)

    def increment_bar(self):
        self.y_pos -= self.increment_amount
        self.height += self.increment_amount
        self.rect.update(self.x_pos, self.y_pos, self.width, self.height)

class Game:
    def __init__(self):

        self._pygame_init()
        self.bars = [Bar(x_pos * 60, WINDOW_HEIGHT, 'darkslategray1', x_pos) for x_pos in range(20)]

        self.mean = 10
        self.diviation = 10

    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption('Bar Race')
        self.clock = pygame.time.Clock()

    def _find_higest_bar(self):
        return min(bar.y_pos for bar in self.bars)

    def _return_index(self, highest_bar):
        return next(bar.index for bar in self.bars if bar.y_pos == highest_bar)

    def update_higest_bar(self):
        highest_bar_index = self._return_index(self._find_higest_bar())
        for bar in self.bars:
            bar.highest = (bar.index == highest_bar_index)

    def accept_reject_algorithm(self, squared=True):
        random_number_one = randint(0, 19)
        if squared:
            probability = random_number_one ** 2
        else:
            probability = random_number_one
        random_number_two = randint(0, 19)
        if random_number_two < probability:
            return random_number_one

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN and pygame.K_SPACE:
                    for bar in self.bars:
                        bar.y_pos = WINDOW_HEIGHT
                        bar.height = 0

            for bar in self.bars: ### test
                random_index = self.accept_reject_algorithm()
                if bar.index == random_index:
                    bar.increment_bar()

            # for bar in self.bars:
            #     random_index = max(0, min(19, int(gauss(10, 4))))
            #     if bar.index == random_index:
            #         bar.increment_bar()

            self.update_higest_bar()

            self.window.fill('grey18')
            for bar in self.bars:
                bar.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        