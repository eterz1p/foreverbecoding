import pygame
from pygame.sprite import Sprite

class Block(Sprite):
    """Simple block class"""
    def __init__(self, main_file):
        super().__init__()
        #przypisujemy ustawienia ekranu i settingsy z glownego pliku gry
        self.screen = main_file.screen
        self.settings = main_file.settings

        self.image = pygame.image.load('images/block/block.png')
        self.rect = self.image.get_rect()

