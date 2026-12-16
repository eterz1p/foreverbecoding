import pygame
from bullet import Bullet

class Character:
    """Klasa postaci głównej"""
    def __init__(self, screen, bullet):
        self.screen = screen
        self.bullet = bullet
        self.image = pygame.image.load('images/char.bmp')
        self.image = pygame.transform.scale(self.image, (50, 50))
        self.rect = self.image.get_rect()
        self.rect.center = self.screen.get_rect().center

        #movement flag
        self.movement_right = False
        self.movement_left = False
        self.movement_down = False
        self.movement_up = False

        #bullet import
        self.bullet = Bullet(self.screen)

    def draw(self):
        """Draws character on the screen"""
        self.screen.blit(self.image, self.rect)

    def shoot(self):
        kordy = (self.rect.x, self.rect.y)
        
            
    def move_char(self):
        """porusza postac"""
        if self.movement_right and self.rect.x <= 1155:
            self.rect.x += 6
            print(self.rect.x)
        if self.movement_left and self.rect.x >= -5:
            self.rect.x -= 6.5
        if self.movement_down and self.rect.y <= 750:
            self.rect.y += 6
        if self.movement_up and self.rect.y >= 0:
            self.rect.y -= 6.5

        
    