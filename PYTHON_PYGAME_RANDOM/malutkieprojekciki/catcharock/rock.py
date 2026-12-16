import pygame
from pygame.sprite import Sprite

class Rock(Sprite):
    """Falling rock class"""
    def __init__(self, main_file):
        """Cechy opisujace kamien"""
        super().__init__()

        # bierze z glownego pliku dostep do paru rzeczy
        self.screen = main_file.screen
        self.settings = main_file.settings
        self.clock = main_file.clock
        self.player = main_file.player

        # Tworzy kamienia
        self.rect = pygame.Rect(0, 0, self.settings.rock_width, 
            self.settings.rock_height)
             
    def draw_rock(self):
        """Draws rock on the screen"""
        pygame.draw.rect(self.screen, self.settings.rock_color, self.rect)

    def update_rock(self):
        """Makes falling rock"""
        self.rect.y += self.settings.rock_speed

    def floor_collision(self):
        """Chcecks if rock touched the floor"""
        return (self.rect.top >= self.settings.screen_height)
    
    def player_collision(self):
        """Checks if rock touched the player"""
        return (pygame.Rect.colliderect(self.rect, self.player.rect))

    def calculate_distance(self, player_rect):  # TEST
        """Oblicza dystans miedzy playerem a kamieniem uzywajac pitagorasa"""
        a = self.rect.centerx - player_rect.centerx
        b = self.rect.centery - player_rect.centery
        distance = (a**2 + b**2) ** 0.5
        if distance <= 100:
            print("Pocisk sie zbliza")
        else:
            print(distance)
        


