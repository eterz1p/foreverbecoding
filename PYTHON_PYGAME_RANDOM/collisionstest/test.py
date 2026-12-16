import pygame
import sys
import math
vec = pygame.math.Vector2

WINDOW_WIDTH, WINDOW_HEIGHT = 1200, 800

SCREEN = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
CLOCK = pygame.time.Clock()

POINT_RADIUS = 20

class TrigVisual:
    def __init__(self, center, radius):
        
        self.center = pygame.math.Vector2(center)
        self.radius = radius

        self.ui_color = 'orange'
        self.ui_width = 5  

        self.point_on_circle = vec()
        self.cos = 0 # start out as 0
        self.sin = 0

    def update(self, mouse_pos):
        dx, dy = self.diff_to_point(point=mouse_pos)
        cos, sin = self.calculate_cos_sin(dx, dy)

        self.point_projection(cos, sin)
        print(self.angle(dx, dy, degrees=False))

    def draw(self, screen):
        self._cartesian_lines(screen)
        self._circle(screen)

        self._ratios_animation(screen)

    def diff_to_point(self, point):
        # Find diffrence to point
        dx = point[0] - self.center.x
        dy = point[1] - self.center.y
        return dx, dy

    def calculate_cos_sin(self, dx, dy):
        # lenght from pythagotas
        hypotenuse = math.sqrt(dx**2 + dy**2)

        # when theres no hypotenuse theres no triangle
        if hypotenuse == 0:
            cos, sin = 0, 0
        else:
            cos = (dx/hypotenuse)
            sin = (dy/hypotenuse)
        
        return cos, sin
    
    def point_projection(self, cos, sin):   
        point_x, point_y = cos * self.radius, sin * self.radius # scale sin by applying hypotenuse(self.radius)
        circle_x, circle_y = point_x + self.center[0], point_y + self.center[1] # allign with center

        self.point_on_circle.x = circle_x # update point
        self.point_on_circle.y = circle_y

    def angle(self, dx, dy, degrees=True):
        radians = -math.atan2(dy, dx)
        if radians < 0:
            radians += math.pi * 2
        angle = math.degrees(radians)
        if degrees:
            return angle
        return radians

    def _circle(self, screen):
        pygame.draw.aacircle(screen, self.ui_color, self.center, self.radius, self.ui_width)

    def _cartesian_lines(self, screen):
        pygame.draw.line(screen, self.ui_color, (0, WINDOW_HEIGHT//2), (WINDOW_WIDTH, WINDOW_HEIGHT//2), self.ui_width)
        pygame.draw.line(screen, self.ui_color, (WINDOW_WIDTH//2, 0), (WINDOW_WIDTH//2, WINDOW_HEIGHT), self.ui_width)

    def _ratios_animation(self, screen):
        # Draw pointer
        pygame.draw.line(screen, 'red', self.center, self.point, 5)
        pygame.draw.circle(screen, 'red', self.point, 10)

        # Draw sine line
        pygame.draw.line(screen, 'blue', self.center, (0,0))       

trig_visual = TrigVisual(center=(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2), radius=300)
run = True
pygame.init()

while run:
    mouse_pos = pygame.mouse.get_pos()

    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            pygame.quit()
            sys.exit()

    trig_visual.update(mouse_pos)

    SCREEN.fill('black')

    trig_visual.draw(SCREEN)

    pygame.display.flip()
    CLOCK.tick(144)

pygame.quit()