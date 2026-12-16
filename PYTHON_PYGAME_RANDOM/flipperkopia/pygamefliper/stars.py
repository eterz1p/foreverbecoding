import pygame

class Stars:
    """Simple moon class"""
    def __init__(self, main_file):
        """initializuje rzeczy potrzebne"""
        self.screen = main_file.screen
        self.sprites = main_file.sprites
        self.screen_rect = main_file.screen.get_rect()

        self.image = pygame.image.load('images/nightsky/star1.png')
        self.rect = self.image.get_rect()

        # testowe x, y positon
        self.rect.x = 400
        self.rect.y = 400

        #timery
        self.clock = 0
        self.timer = 0
        
    def draw_star(self):
        """Rysuje animowana gwizde"""
        if self.clock == len(self.sprites.stars_sprites):
            self.clock = 0
            self.timer = 0
        sprite = (self.sprites.stars_sprites[self.clock])
        self.screen.blit(sprite, self.rect)
        self.timer += 1
        if self.timer == 12:
            self.clock += 1
            self.timer = 0
        
