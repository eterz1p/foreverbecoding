import pygame

class Settings:
    """Settings class"""
    def __init__(self):
        """Ustawienia gry"""

        # Font Load
        self.font = pygame.font.Font('font/shred.otf', 64)

        # Ustawienia ekranu
        self.screen_width = 800
        self.screen_height = 800
        self.bg_color = (66, 164, 245)
        self.menu_color = (0, 0, 0)
        
        # Ustawienia FPS
        self.framerate = 30

        # Ustawienia Gracza
        self.player_height = 15
        self.player_width = 100
        self.player_color = 'black'
        self.player_speed = 5

        # Ustawienia kamienia
        self.rock_height = 30
        self.rock_width = 30
        self.rock_color = 'red'
        self.rock_speed = 5
        self.rock_numer = 30

        