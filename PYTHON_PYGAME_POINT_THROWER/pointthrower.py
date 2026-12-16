import pygame
import math

WINDOW_WIDTH = 1600
WINDOW_HEIGHT = 900
FPS = 144

POINT_COLOR = 'coral'
POINT_RADIUS = 1
SCREEN_CENTER = WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2

class Square:

    VERTICES = [pygame.math.Vector2(1, 0),
                pygame.math.Vector2(0, -1),
                pygame.math.Vector2(-1, 0),
                pygame.math.Vector2(0, 1)]

    def __init__(self, size: int, position: tuple[int, int], color: tuple[int, int, int], other_square=None, orot=False):

        if other_square:
            self.other_square = other_square
        else:
            self.other_square = None
        
        self.size = size
        self.color = color
        self.position = pygame.math.Vector2(position)

        self.origin_points = [pygame.math.Vector2(v) for v in Square.VERTICES]
        self.projected_points = []
        self.project_points()

        self.angle = 0
        self.base_size = size 
        self.oscilation_value = 0
        self.sin_value = 0

    def update(self, degrees):
        self.rotate_points(degrees)
        self.project_points()

    # def rotate_point(self, degrees, witch):
    #     self.angle = (self.angle + degrees) % 360
    #     radians = math.radians(self.angle)
    #     cos_theta = math.cos(radians)
    #     sin_theta = math.sin(radians)

    #     self.origin_points[witch].x = cos_theta * Square.VERTICES[witch].x + sin_theta * Square.VERTICES[witch].y
    #     self.origin_points[witch].y = -sin_theta * Square.VERTICES[witch].x + cos_theta * Square.VERTICES[witch].y

    def rotate_points(self, degrees):
        self.angle = (self.angle + degrees) % 360
        radians = math.radians(self.angle)

        cos_theta = math.cos(radians)
        sin_theta = math.sin(radians)

        for i, template_point in enumerate(Square.VERTICES):
            # apply rotation matrix multiplication in 2D
            self.origin_points[i].x = cos_theta * template_point.x + sin_theta * template_point.y
            self.origin_points[i].y = -sin_theta * template_point.x + cos_theta * template_point.y

    def breath(self, value: float):
        self.oscilation_value = (self.oscilation_value + value) % (math.pi*2)
        self.sin_value = (math.sin(self.oscilation_value) + 1) / 2
        self.size = (self.base_size * self.sin_value) + 30

    def project_points(self):
        self.projected_points = [point * self.size + self.position for point in self.origin_points]

    def draw(self, screen):
        for i, point in enumerate(self.projected_points):
            pygame.draw.circle(screen, self.color, point, POINT_RADIUS)
            if self.other_square:
                pygame.draw.line(screen, self.color, point, self.other_square.projected_points[i], 5)
        pygame.draw.lines(screen, self.color, True, self.projected_points, 5)

class Game:
    def __init__(self):

        self._pygame_init()

    def _pygame_init(self):
        pygame.init()
        self.screen = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def run(self):

        squares = []
        square_one = Square(size=100, position=SCREEN_CENTER, color='orange')
        square_two = Square(size=100, position=(WINDOW_WIDTH//2+50, WINDOW_HEIGHT//2), color='orange', other_square=square_one)
        squares.append(square_one)
        squares.append(square_two)

        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            for square in squares:
                square.update(degrees=0.5)

            self.screen.fill('grey18')
            for square in squares:
                square.draw(self.screen)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        