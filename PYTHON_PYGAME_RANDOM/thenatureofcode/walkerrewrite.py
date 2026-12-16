import pygame
from perlin_noise import PerlinNoise
from random import randint, gauss, choice
from math import inf
import targets

WINDOW_WIDTH = 1800
WINDOW_HEIGHT = 1200
FPS = 20

class Walker:

    all_walkers = []

    def __init__(self, center=False, standard_size=False):
        
        pos = (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2) if center else (randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT))
        self.pos = pygame.math.Vector2(pos)

        self.noise = PerlinNoise(octaves=4, seed=randint(0, 4000))
        self.step_lower_bound, self.step_upper_bound = 2, 5
        self.t_noise = 0
        self.update_noise_value = choice([0.1, 0.01, 0.001])

        self.color = tuple(randint(0, 255) for _ in range(3))
        self.trail_color = self.color
        self.trail_points = [[(self.pos.x, self.pos.y)]]
        
        if standard_size:
            self.head_radius = 5
            self.trail_width = 3
            self.trail_point_limit = 15
            self.scent_area = 120
            self.eat_distance = 10
        else:
            walker_mean = 10
            standard_deviation = 4
            self.head_radius = 5
            self.trail_width = 3
            self.trail_point_limit = max(5, min(int(gauss(walker_mean, standard_deviation)), 20))
            self.scent_area = 120
            self.eat_distance = 10

        self.target_in_memory = []

        self.draw_scent_area = True
        Walker.all_walkers.append(self)

    def _draw_trail(self, window):
        for point in self.trail_points:
            if len(point) > 1:
                pygame.draw.line(window, self.trail_color, point[0], point[1], self.trail_width)

    def _remove_trail_point(self):
        if len(self.trail_points) >= self.trail_point_limit:
            self.trail_points.pop(0)

    def _update_trail_point(self):
        for trail_point in self.trail_points:
            if len(trail_point) <= 1:
                trail_point.append((self.pos.x, self.pos.y))
        self.trail_points.append([(self.pos.x, self.pos.y)])
        self._remove_trail_point()
    
    def _draw_scent_area(self, window):
        pygame.draw.circle(window, 'red', self.pos, self.scent_area, 1)

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.head_radius)
        self._draw_trail(window)
        if self.draw_scent_area:
            self._draw_scent_area(window)

    def eat_food(self, meals):
        if self.target_in_memory and self.pos.distance_to(self.target_in_memory[0].pos) <= self.eat_distance:
            for food in meals:
                if food is self.target_in_memory[0]:
                    meals.remove(food)

    def _remap_noise(self, noise_value, target_min, target_max):
        # Perlin noise typically outputs between -1 and 1
        normalized = (noise_value + 1) / 2  # Normalize to 0-1 range
        return normalized * (target_max - target_min) + target_min

    def update(self, update_bool, meals):
        if update_bool:

            self.update_current_target(meals)
            self.eat_food(meals)
            print(self.target_in_memory) # DEBUG

            step_size = self._remap_noise(self.noise([self.t_noise]), self.step_lower_bound, self.step_upper_bound)
            self.t_noise += 0.1
            print(self.t_noise)
            

            if self.target_in_memory:
                x_step, y_step = self.walker_homing(step_size, self.target_in_memory[0].pos)

            elif not self.target_in_memory:
                x_step = randint(-1, 1)
                y_step = randint(-1, 1)

            self.pos.x += x_step * step_size
            self.pos.y += y_step * step_size

            self._update_trail_point()

    def _select_random_spot(self):
        random_x_pos = randint(10, WINDOW_WIDTH -10)
        random_y_pos = randint(10, WINDOW_HEIGHT -10)
        return random_x_pos, random_y_pos
      
    def _change_target_state(self):
        self.target_found = not self.target_found

    def _check_for_food_in_scent_area(self, meals):
        try:
            found_food = next(food for food in meals if self.pos.distance_to(food.pos) <= self.scent_area)
            return found_food
        except StopIteration:
            return False
        
    def update_current_target(self, meals):
        found_food = self._check_for_food_in_scent_area(meals)
        if found_food:
            if len(self.target_in_memory) <= 0:
                self.target_in_memory.append(found_food)
            elif found_food != self.target_in_memory[0] and len(self.target_in_memory) >= 1:
                self.target_in_memory.pop()
        elif not found_food and len(self.target_in_memory) >= 1:
            self.target_in_memory.pop()

    def walker_homing(self, step_size, target_pos):

        new_pos = self.pos.copy()
        best_distance = inf
        best_x_step, best_y_step = 0, 0

        for move in range(9):
            x_step = randint(-1, 1)
            y_step = randint(-1, 1)
            new_pos.x += x_step * step_size
            new_pos.y += y_step * step_size
            distance = new_pos.distance_to(target_pos)
            if distance < best_distance:
                best_distance = distance
                best_x_step, best_y_step = x_step, y_step

        return best_x_step, best_y_step

class Game:
    def __init__(self, number_of_walkers):

        if number_of_walkers <= 0:
            raise ValueError("Number of walkers must be positive!")
        
        self._pygame_init()
        self.simulation_switch = False

        self.walkers = [Walker() for _ in range(number_of_walkers)]
        self.meals = []

    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def add_food(self, mouse_pos):
        self.meals.append(targets.Food(mouse_pos[0], mouse_pos[1]))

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
                    if event.key == pygame.K_q and self.meals:
                        self.meals.pop(0)
                if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                    self.add_food(mouse_pos)
                    
            # UPDATE
            for walker in self.walkers:
                walker.update(self.simulation_switch, self.meals)
                print(walker.all_walkers)

            # DRAW
            self.window.fill('black')
            for food in self.meals:
                food.draw(self.window)
            for walker in self.walkers:
                walker.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game(number_of_walkers=1)
    game.run()