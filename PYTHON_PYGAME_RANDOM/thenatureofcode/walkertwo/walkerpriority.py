import pygame
from perlin_noise import PerlinNoise
from random import randint, gauss, choice
from math import inf
import targetclass as tc

WINDOW_WIDTH = 1800
WINDOW_HEIGHT = 1200
FPS = 20

EIGHT_DIRECTIONS = {
    'N': 0,    # North
    'NE': 45,  # Northeast
    'E': 90,   # East
    'SE': 135, # Southeast
    'S': 180,  # South
    'SW': 225, # Southwest
    'W': 270,  # West
    'NW': 315  # Northwest
}

class Enemy:
    def __init__(self, pos_x, pos_y):

        pos = (pos_x, pos_y)
        self.pos = pygame.math.Vector2(pos)

        self.color = 'red'
        self.radius = 10

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, 10)

class Walker:

    all_walkers = [] # maybe i'll use it

    def __init__(self, center=True, standard_size=True):
        
        pos = (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2) if center else (randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT))
        self.pos = pygame.math.Vector2(pos)
        self.trail_points = [[(self.pos.x, self.pos.y)]]

        self.noise = PerlinNoise(octaves=4, seed=randint(0, 4000))
        self.step_lower_bound, self.step_upper_bound = 2, 5
        self.update_noise_value = choice([0.1, 0.01, 0.001])
        self.t_noise = 0

        self.color = tuple(randint(0, 255) for _ in range(3))
        self.trail_color = self.color

        self.head_radius = 5 if standard_size else max(3, min(int(gauss(5, 2)), 7))
        self.trail_width = 3 if standard_size else max(3, min(int(gauss(5, 2)), 7))
        self.trail_point_limit = 15 if standard_size else max(5, min(int(gauss(10, 4)), 20))
        self.scent_range = 120 if standard_size else max(80, min(int(gauss(120, 30)), 200))
        self.eat_distance = 10 

        self.target_priority = {1: [], 2: [], 3: []} # 1 reserved for most important moves
        self.direction_points = []
        self.targets_in_scent_range = []
        self.predators_in_scent_range = []
        self.new_vector = []

        self.debug_draw = True

        Walker.all_walkers.append(self) # maybe i'll use it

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
    
    def _draw_scent_range(self, window):
        pygame.draw.circle(window, 'red', self.pos, self.scent_range, 1)

    def _draw_eat_distance(self, window):
        pygame.draw.circle(window, 'yellow', self.pos, self.eat_distance, 1)

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.head_radius)
        self._draw_trail(window)
        if self.debug_draw:
            self._draw_scent_range(window)
            self._draw_eat_distance(window)
            if self.direction_points:
                for point in self.direction_points:
                    pygame.draw.circle(window, 'blue', point, 5)
            if self.new_vector:
                pygame.draw.circle(window, 'red', self.new_vector[0], 5)

    def _normalize_noise(self, noise_value, target_min, target_max):
        normalized = (noise_value + 1) / 2  # Normalize to 0-1 range
        return normalized * (target_max - target_min) + target_min
    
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

    def _update_targets_in_scent_range(self, targets):
        self.targets_in_scent_range = [
            target for target in targets
            if self.pos.distance_to(target.pos) <= self.scent_range
        ]
        
    def add_targets_by_priority(self, targets):
        self._update_targets_in_scent_range(targets)
        for value in self.target_priority:
            self.target_priority[value] = [target for target in self.targets_in_scent_range if value == target.priority]

    def _get_first_none_empty_priority(self):
        for priority in self.target_priority:
            if self.target_priority[priority]:
                return priority

    def _update_predators_in_scent_range(self, predators):
        self.predators_in_scent_range = [
            predator for predator in predators
            if self.pos.distance_to(predator.pos) <= self.scent_range
        ]

    def create_eight_direction_points(self):
        points = []
        for angle in range(0, 360, 45):
            vec = pygame.math.Vector2(0, -self.scent_range).rotate(angle)
            pt_x, pt_y = self.pos.x + vec.x, self.pos.y + vec.y
            vector = pygame.math.Vector2(pt_x, pt_y)
            points.append(vector)
        return points

    def determine_fatherest_point(self, predators):
        fatherest_point = -inf
        for point in self.direction_points:
            run_point = point.distance_to(predators[0].pos)
            if run_point >= fatherest_point:
                fatherest_point = run_point
                best_vector = point
        return best_vector
     
    def scale_best_vector(self, vector):
        scaled_vector = pygame.math.Vector2(vector.x - self.pos.x, vector.y - self.pos.y)
        scaled_vector.scale_to_length(scaled_vector.length() * 3)
        new_point = (self.pos.x + scaled_vector.x, self.pos.y + scaled_vector.y)
        vector = pygame.math.Vector2(new_point)
        self.new_vector.append(vector)

    def flee_from_predator(self, predators): # TODO
        self._update_predators_in_scent_range(predators)
        if self.predators_in_scent_range:
            self.direction_points = self.create_eight_direction_points()
            fatherest_vector_from_predator = self.determine_fatherest_point(predators)
            self.scale_best_vector(fatherest_vector_from_predator)

    def get_target_pos(self):
        priority = self._get_first_none_empty_priority()
        return self.target_priority[priority][0].pos

    def _are_there_any_targets(self):
        return any(self.target_priority.values())
    
    def eat_food(self, targets_main_class):
        for target in self.targets_in_scent_range:
            if isinstance(target, tc.Food) and self.pos.distance_to(target.pos) <= self.eat_distance:
                targets_main_class.remove(target)

    def update(self, update_bool, targets_main_class, predators_main_class):
        if update_bool:

            step_size = self._normalize_noise(self.noise([self.t_noise]), self.step_lower_bound, self.step_upper_bound)
            self.t_noise += self.update_noise_value

            self.flee_from_predator(predators_main_class)
            self.add_targets_by_priority(targets_main_class)

            # print(self.target_priority) # debugging
            # print(self.predators_in_scent_range) # debugging
            # print(self.direction_points) # debuggg

            if self._are_there_any_targets():
                x_step, y_step = self.walker_homing(step_size, self.get_target_pos())
            else:
                x_step = randint(-1, 1)
                y_step = randint(-1, 1)

            self.pos.x += x_step * step_size
            self.pos.y += y_step * step_size

            self.eat_food(targets_main_class)
            self._update_trail_point()

class Game:
    def __init__(self, number_of_walkers):

        if number_of_walkers <= 0:
            raise ValueError("Number of walkers must be positive!")
        
        self._pygame_init()
        self.simulation_switch = False

        self.walkers = [Walker() for _ in range(number_of_walkers)]
        self.predators = [Enemy(600, 600) for _ in range(1)]
        self.targets = []

    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def add_target(self, mouse_pos, priority):
        self.targets.append(tc.Food(mouse_pos[0], mouse_pos[1], priority=priority))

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
                        print(mouse_pos)
                    if event.key == pygame.K_q and self.targets:
                        self.targets.pop(0)
                    if event.key == pygame.K_z:
                        for walker in self.walkers:
                            walker.direction_points = walker.create_eight_direction_points()
                if event.type == pygame.MOUSEBUTTONDOWN:
                    self.add_target(mouse_pos, event.button)
                    
            # UPDATE
            for walker in self.walkers:
                walker.update(self.simulation_switch, self.targets, self.predators)

            # DRAW
            self.window.fill('black')

            for target in self.targets:
                target.draw(self.window)

            for walker in self.walkers:
                walker.draw(self.window)

            for predator in self.predators:
                predator.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game(number_of_walkers=1)
    game.run()