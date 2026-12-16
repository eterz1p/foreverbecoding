import pygame

class Target:
    def __init__(self, pos_x, pos_y, priority):

        self.pos = pygame.math.Vector2(pos_x, pos_y)
        self.priority = priority

class MoveDirection(Target):
    def __init__(self, pos_x, pos_y, priority):
        super().__init__(pos_x, pos_y, priority)

        self.pos = pygame.math.Vector2(pos_x, pos_y)
        self.priority = 1

class Food(Target):
    def __init__(self, pos_x, pos_y, priority):
        super().__init__(pos_x, pos_y, priority)

        self.radius = 4

        # if priority == 1:
        #     raise ValueError('Food cannot be priority 1')
        
        self.color = 'yellow' if priority == 1 else 'red' if priority == 2 else 'blue'

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.pos, self.radius)
