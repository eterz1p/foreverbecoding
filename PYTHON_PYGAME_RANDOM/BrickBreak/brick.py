import pygame
from copy import deepcopy
from settings import WINDOW_HEIGHT, WINDOW_WIDTH, BRICK_HEIGHT, BRICK_WIDTH, BRICK_COLOR
vec = pygame.math.Vector2

class Brick:
    def __init__(self, width, height, pos, color):

        self.width = width
        self.height = height
        self.color = color
        self.position =  vec(pos)

        self.surf = pygame.surface.Surface((self.width, self.height))
        self.rect = self.surf.get_rect(topleft = self.position)
        self.surf.fill(self.color)

        self.was_hit = False

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def hit(self):
        self.was_hit = True

class BrickLayer:
    def __init__(self):

        self.horizontal_spacing = 20
        self.vertical_spacing = 20
        self.rows = 7

        self.board_for_reset = []

    def optimal_placement(self):
        pass

    def update_brick_status(self, bricks):
        return [brick for brick in bricks if not brick.was_hit]
    
    def reset(self):
        return self.board_for_reset
  
    def lay_bricks(self, start_x, start_y):
        bricks = []

        for col in range(WINDOW_WIDTH // BRICK_WIDTH):
            for row in range(self.rows):

                brick = Brick(BRICK_WIDTH,
                              BRICK_HEIGHT,
                              pos=((col * (BRICK_WIDTH + self.horizontal_spacing) + start_x,
                                    row * (BRICK_HEIGHT + self.vertical_spacing) + start_y)),
                                    color=BRICK_COLOR)
            
                if brick.rect.right < WINDOW_WIDTH:

                    bricks.append(brick)

        self.board_for_reset = deepcopy(bricks)
        return bricks


