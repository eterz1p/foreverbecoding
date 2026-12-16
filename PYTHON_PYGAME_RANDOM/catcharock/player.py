import pygame

class Player:
    """Class representing paletka"""
    def __init__(self, main_file):
        
        # Czerpiemy screena i settingsy z mainfile
        self.screen = main_file.screen
        self.settings = main_file.settings
        self.color = self.settings.player_color

        # Tworzy rect postaci
        self.rect = pygame.Rect(0, 0, self.settings.player_width, 
            self.settings.player_height)
        
        # Tworzy rect okienka i ustawia playera na srodku recta okienka
        self.screen_rect = self.screen.get_rect()
        self.rect.midbottom = self.screen_rect.midbottom
        
        # Movement flags
        self.right = False
        self.left = False

    def draw_player(self):
        """Draws player on screen wich follows mouse"""
        if pygame.mouse.get_pos() != (0, 0) and ((50) <= pygame.mouse.get_pos()[0] <= (self.settings.screen_width - 50)):
            self.rect.centerx = pygame.mouse.get_pos()[0]
        pygame.draw.rect(self.screen, self.color, self.rect)

    def update_player(self):
        """Updates player position based on A/D movement"""
        if self.right and self.rect.right <= self.screen_rect.right: 
            self.rect.x += self.settings.player_speed
        elif self.left and self.rect.left >= self.screen_rect.left:
            self.rect.x -= self.settings.player_speed

    def player_rock_collide(self, rock_rect):
        """Chcecks collisions beetween player and rock"""
        return pygame.Rect.colliderect(self.rect, rock_rect)
