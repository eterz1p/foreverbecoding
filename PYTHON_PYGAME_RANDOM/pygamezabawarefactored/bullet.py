import pygame

class Bullet:
    """Obiekt kuli"""
    def __init__(self, screen, start_pos):
        self.screen = screen
        self.image = pygame.image.load('images/bullet.bmp')
        self.pos = start_pos
        self.rect = pygame.Rect(self.pos[0], self.pos[1], self.pos[2], self.pos[3])   

        self.speed = 5


    def draw(self):
        """Drawuje na screen kule"""
        self.screen.blit(self.image, self.rect)

    def fly(self):
        """updates to bullet position"""
        self.rect.x += 10

        