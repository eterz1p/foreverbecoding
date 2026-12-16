import pygame
from random import randint, gauss
from math import inf

WINDOW_WIDTH = 600 * 3
WINDOW_HEIGHT = 400 * 3

FPS = 20

class Walker:
    def __init__(self, trail=True, center=False):
        
        pos = (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2) if center else (randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT))
        self.pos = pygame.math.Vector2(pos)
        
        self.color = tuple(randint(0, 255) for _ in range(3))
        self.trail = trail
        self.random = False

        self.radius = 5
        self.walker_mean = 10
        self.deviation = 4
        self.step_size = max(2, min(int(gauss(self.walker_mean, self.deviation)), 20)) # 10
        # self.step_size = 10

        if self.trail:
            self.trail_point_limit = max(5, min(int(gauss(self.walker_mean, self.deviation)), 20)) #15
            # self.trail_point_limit = 15
            self.trail_width = 3
            self.trail_color = self.color
            self.trail_points = [[(self.pos.x, self.pos.y)]]

    def _draw_trail(self, window):
        for point in self.trail_points:
            if len(point) > 1:
                pygame.draw.line(window, self.trail_color, point[0], point[1], self.trail_width)

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.radius)
        if self.trail:
            self._draw_trail(window)

    def take_step(self, update_bool, mouse_pos):
        if update_bool:
            if self.random or not pygame.mouse.get_focused():
                x_step = randint(-1, 1)
                y_step = randint(-1, 1)
            else:
                x_step, y_step = self.mouse_homing(mouse_pos)

            self.pos.x += x_step * self.step_size
            self.pos.y += y_step * self.step_size

            if self.trail:
                self._update_trail_point()

    def mouse_homing(self, mouse_pos):
        vectorized_mouse_pos = pygame.math.Vector2(mouse_pos)
        new_pos = self.pos.copy()
        best_distance = inf
        best_x_step, best_y_step = 0, 0
        for move in range(9):
            x_step = randint(-1, 1)
            y_step = randint(-1, 1)
            new_pos.x += x_step * self.step_size
            new_pos.y += y_step * self.step_size
            distance = new_pos.distance_to(vectorized_mouse_pos)
            if distance < best_distance:
                best_distance = distance
                best_x_step, best_y_step = x_step, y_step
        return best_x_step, best_y_step
     
    def _remove_trail_point(self):
        if len(self.trail_points) >= self.trail_point_limit:
            self.trail_points.pop(0)

    def _update_trail_point(self):
        for trail_point in self.trail_points:
            if len(trail_point) <= 1:
                trail_point.append((self.pos.x, self.pos.y))
        self.trail_points.append([(self.pos.x, self.pos.y)])
        self._remove_trail_point()

    def _walker_out_of_bounds(self):
        return (self.pos.x >= WINDOW_WIDTH or self.pos.x <= 0 or
                self.pos.y >= WINDOW_HEIGHT or self.pos.y <= 0)

class Game:
    def __init__(self, number_of_walkers):

        if number_of_walkers <= 0:
            raise ValueError("Number of walkers must be positive!")
        self._pygame_init()

        self.walkers = [Walker() for _ in range(number_of_walkers)]
        self.simulation_switch = False

    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    if event.key == pygame.K_SPACE:
                        self.simulation_switch = not self.simulation_switch

            # UPDATE
            for walker in self.walkers:
                walker.take_step(self.simulation_switch, mouse_pos)

            # DRAW
            self.window.fill('black')
            for walker in self.walkers:
                walker.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game(50)
    game.run()