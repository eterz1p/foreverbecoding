import pygame
from pygame.sprite import Sprite

class Drops(Sprite):
    """Rain class"""
    def __init__(self, main_file):
        super().__init__()
        # Pobieramy z glownej klasy ekran i settingsy
        self.screen = main_file.screen
        self.settings = main_file.settings
        self.sprites = main_file.sprites

        self.image = pygame.image.load('images/rain/drop.png')
        self.image = pygame.transform.scale(self.image, (50, 50))
        self.rect = self.image.get_rect()

    def update(self):
        """Spada kropla wody"""
        self.rect.y += 20

    def check_floor(self):
        """Detekscja kolizji na ziemi"""
        return (self.rect.bottom >= self.settings.screen_height - 100)
    
    def draw_splash(self, splash_pos):
        """Drawuje splasha w miejscu gdzie spada kropla"""
        splash_pos.y = splash_pos.y + 25
        splash_pos.x = splash_pos.x + 5
        sprite = (self.sprites.splash_sprites[2])
        self.screen.blit(sprite, splash_pos)





