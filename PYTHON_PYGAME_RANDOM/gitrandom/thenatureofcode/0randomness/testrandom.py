class PerlinWalker:
    def __init__(self, center=True):
        
        pos = (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2) if center else (randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT))
        self.pos = pygame.math.Vector2(pos)

        self.color = tuple(randint(0, 255) for _ in range(3))
        self.trail_color = self.color
        self.trail_points = [[(self.pos.x, self.pos.y)]]

        self.t = 0

        self.head_radius = 5
        self.trail_width = 3
        self.step_size = 10
        self.trail_point_limit = 15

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

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.head_radius)
        self._draw_trail(window)

    def remap_noise(self, noise_value, target_min, target_max):
        # Perlin noise typically outputs between -1 and 1
        normalized = (noise_value + 1) / 2  # Normalize to 0-1 range
        return normalized * (target_max - target_min) + target_min

    def update(self, update_bool, noise, perlin_noise=True):
        if update_bool:
            if perlin_noise:

                x_step = randint(-1, 1)
                y_step = randint(-1, 1)

                step_size = self.remap_noise(noise([self.t]), 2, 5)

                print(step_size)
                self.pos.x += x_step * step_size
                self.pos.y += y_step * step_size

                self.t += 0.2
            else:
                x_step = randint(-1, 1)
                y_step = randint(-1, 1)
                self.pos.x += x_step * self.step_size
                self.pos.y += y_step * self.step_size

        
            self._update_trail_point()