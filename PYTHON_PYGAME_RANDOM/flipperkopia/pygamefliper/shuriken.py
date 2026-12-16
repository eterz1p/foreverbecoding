import pygame

class Shuriken:
    """Reprezentuje szurineksy"""
    def __init__(self, main_file):
        """Initializing shuriken"""
        # variable do rotowania spritami
        self.rotate = 0
        # podpinamy do rzeczy z main file zeby mial dostep do screen sprite i settings
        self.screen = main_file.screen
        self.settings = main_file.settings
        self.sprites = main_file.sprites
        self.ninja = main_file.ninja
        self.rect = pygame.Rect(self.ninja.rect)

    def draw_shuriken(self):
        """Drawuje odpowiedniego shurikena"""
        if self.rotate > 1:
            self.rotate = 0
        sprite = self.sprites.shuriken[self.rotate]
        self.screen.blit(sprite, self.rect)
        self.rotate += 1
     
    def update(self):
        """Updejtuje pozycje shurineka prawego"""
        self.rect.x += self.settings.shuriken_speed

    def update_left(self):
        """Updejtuje pozycje szurikena lewego"""
        self.rect.x -= self.settings.shuriken_speed

    
        