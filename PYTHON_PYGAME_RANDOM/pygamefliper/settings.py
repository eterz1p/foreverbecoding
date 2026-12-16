import pygame

class Settings:
    """Class to manage all game settings"""
    def __init__(self):
        """ustawienia gry"""

        # Ustawienia ekranu
        self.screen_width = 1200
        self.screen_height = 800
        self.screen_color = (2, 15, 79)
        self.framerate = 60

        # Ustawienia postaci
        self.char_speed = 5
        self.char_jump = 20

        # Gravitacja
        self.gravity_value = 10

        # Shuriken speed
        self.shuriken_speed = 20