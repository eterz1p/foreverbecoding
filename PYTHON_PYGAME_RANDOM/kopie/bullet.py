import pygame

class Bullet:
    """Obiekt kuli"""
    def __init__(self, screen):
        self.screen = screen
        self.image = pygame.image.load('images/bullet.bmp')
        self.rect = self.image.get_rect()
        self.rect.center = self.screen.get_rect().center
        self.speed = 5
        self.fly = False




    
    def draw(self):
        """drawuje bullet na screen"""
        self.screen.blit(self.image, self.rect)

    def start_fly(self):
        self.fly = True

    def stop_fly(self):
        self.fly = False

    def move(self):
        """kula sie rusza"""
        if self.fly:
            self.rect.x += self.speed
        