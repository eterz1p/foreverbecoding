import pygame

class Player:
    """Player class"""

    def __init__(self, main_file):
        """Initializacja playersa"""

        # Czerpiemy screena i settingsy z mainfile
        self.screen = main_file.screen
        self.settings = main_file.settings
        self.color = self.settings.color

        # Tworzy rect postaci
        self.rect = pygame.Rect(0, 0, self.settings.player_width, 
            self.settings.player_height)
        
        # Tworzy rect okienka
        self.screen_rect = self.screen.get_rect()
        
        # Movement flags
        self.right = False
        self.left = False
        self.up = False
        self.down = False

        # Line drawing flag
        self.last_pos = (self.rect.width // 2, self.rect.height // 2)
        self.drawing = False
        self.segments = []
        
              
    def draw_player(self):
        """Draws player on screen"""
        pygame.draw.rect(self.screen, self.color, self.rect)
        while len(self.segments) >= 100:
            self.segments.pop(0)

    def update_player(self):
        """Updates player position"""
        if self.right and self.rect.right <= self.screen_rect.right:
            self.rect.x += self.settings.player_speed
        elif self.left and self.rect.left >= self.screen_rect.left:
            self.rect.x -= self.settings.player_speed
        elif self.up and self.rect.top >= self.screen_rect.top:
            self.rect.y -= self.settings.player_speed
        elif self.down and self.rect.bottom <= self.screen_rect.bottom:
            self.rect.y += self.settings.player_speed

    def get_line(self):
        """Gets cords to draw line"""
        current_pos = self.rect.center
        if self.right or self.left or self.up or self.down:
            self.drawing = True
        else:
            self.drawing = False
        if self.drawing:
            self.segments.append((self.last_pos, current_pos))
            self.last_pos = current_pos

    def draw_line(self):
        """Draw line using cords gathered in get_line"""
        for x, y in self.segments:
            pygame.draw.line(self.screen, (255, 0, 0), x, y, 3)



            


        

        