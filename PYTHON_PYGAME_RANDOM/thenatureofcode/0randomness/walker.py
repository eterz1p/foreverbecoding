import pygame
from random import choice, randint

WINDOW_WIDTH = 300 * 3
WINDOW_HEIGHT = 200 * 3

FPS = 144
 
class Walker:
    def __init__(self, center=True):

        if center:
            self.pos = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
            self.start_pos = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        else:
            self.pos = pygame.math.Vector2(randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT))
            self.start_pos = pygame.math.Vector2(self.pos)

        self.color = (randint(0,255),randint(0,255),randint(0,255))
        self.tail_color = self.color

        self.tail_width = 1
        self.radius = 5
        self.step_size = 1

        self.alive = True
        self.line_draw = True
        self.tail_vanish = True
        self.tail = False

        if self.tail:
            self.tail_points = [[(self.pos.x, self.pos.y)]]

    def draw(self, window):
        if self.alive:
            pygame.draw.circle(window, self.color, self.pos, self.radius)

    def draw_tail(self, window):
        if self.tail:
            if self.tail_vanish and not self.alive and len(self.tail_points) >= 1:
                self.tail_points.pop()
            for point in self.tail_points:
                if len(point) > 1:
                    pygame.draw.line(window, self.tail_color, point[0], point[1], self.tail_width)

    def draw_farthest_point(self, window):
        if self.pos != self.start_pos and self.line_draw:
            pygame.draw.line(window, self.color, self.start_pos, self.pos, self.tail_width)

    def update_pos(self, result_list):
        all_same = len(set(result_list)) == 1
        first_flip = result_list[0]

        if self.alive:
            if all_same:
                if first_flip == 'heads':
                    self.pos.y -= self.step_size
                else:
                    self.pos.y += self.step_size
                self._kill_switch()
                self._add_point()
            else:
                if first_flip == 'heads':
                    self.pos.x += self.step_size
                else:
                    self.pos.x -= self.step_size
                self._kill_switch()
                self._add_point()

    def _add_point(self):
        if self.tail:
            for tail_point in self.tail_points:
                if len(tail_point) <= 1:
                    tail_point.append((self.pos.x, self.pos.y))
            self.tail_points.append([(self.pos.x, self.pos.y)])

    def _kill_switch(self):
        if (self.pos.x <= 0 or self.pos.x >= WINDOW_WIDTH or 
            self.pos.y <= 0 or self.pos.y >= WINDOW_HEIGHT):
            self.alive = False
             
class Game:
    def __init__(self, number_of_walkers):

        if number_of_walkers <= 0:
            raise ValueError("Number of walkers must be positive!")

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

        self.coin = ['heads', 'tails']
        self.number_of_walkers = number_of_walkers
        self.walkers = [Walker() for walker in range(self.number_of_walkers)]
        self.draw = False

    def flip_coin(self, number_of_flips):
        flip_result = []
        for flip in range(number_of_flips):
            flip_result.append(choice(self.coin))
        return flip_result

    def run(self):
        running = True
        while running:
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    self.draw = not self.draw

            if self.draw:
                for walker in self.walkers:
                    walker.update_pos(self.flip_coin(2))
                    walker.radius = 5
            if not self.draw:
                for walker in self.walkers:
                    walker.radius = 0.1

            self.window.fill('black')

            for walker in self.walkers:
                walker.draw(self.window)
                walker.draw_tail(self.window)
                walker.draw_farthest_point(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game(20)
    game.run() 