import pygame
from pygame.sprite import Sprite

class Alien(Sprite):
    """Class representing an alien"""
    def __init__(self, ai_game):
        """Initialize the alien and set it starting position"""
        super().__init__()
        self.screen = ai_game.screen
        self.settings = ai_game.settings

        # Load alien image and set its rect image
        self.image = pygame.image.load('images/alien.bmp')
        self.rect = self.image.get_rect()

        # Set the starting position
        self.rect.x = self.rect.width
        self.rect.y = self.rect.height

        # Store alien horizontal positon as a float
        self.x = float(self.rect.x)

    def check_edges(self):
        """Return True i alien at edge of screen."""
        screen_rect = self.screen.get_rect()
        return (self.rect.right >= screen_rect.right) or (self.rect.left <= 0)
    
    def update(self):
        """Moves the aliens"""
        self.x += (self.settings.alien_speed * self.settings.fleet_direction)
        self.rect.x = self.x