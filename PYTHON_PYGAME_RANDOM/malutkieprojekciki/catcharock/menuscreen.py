import pygame

class Menu:
    """Class for handling menu stuff"""

    def __init__(self, main_file):
        """Inicializacja potrzebnych rzeczy"""
        
        # Czerpiemy z main file screena
        self.screen = main_file.screen
        self.settings = main_file.settings

        #Menu flag
        self.main_menu = True

        # Font import
        self.font = pygame.font.Font('font/shred.otf', 128)
        self.button_font = pygame.font.Font('font/shred.otf', 64)

        # Ustawia text
        self.text = self.font.render("Missa'Rock", True, 'White', 'Black')
        self.text_start = self.button_font.render("Start", True, 'Black')
        self.text_quit = self.button_font.render("Quit", True, 'Black')

        # Ustawia recta title na srodku
        self.text_rect = self.text.get_rect()
        self.text_rect.centerx = self.settings.screen_width // 2 
        self.text_rect.centery = self.settings.screen_height // 5

        # Buttons rects
        self.button_start = pygame.Rect(0, 0, 200, 100)
        self.button_quit = pygame.Rect(0, 0, 200, 100)

        # Ustawia recty buttonów w dobrej pozycji
        self.button_start.centerx = self.settings.screen_width // 5
        self.button_start.centery = self.settings.screen_height // 1.5

        self.button_quit.centerx = self.settings.screen_width * 0.8
        self.button_quit.centery = self.settings.screen_height // 1.5

        self.buttons = [self.button_start, self.button_quit]

        # Ustawia recty do rectyow fontów
        self.text_start_rect = self.text_start.get_rect()
        self.text_quit_rect = self.text_quit.get_rect()

    def align_center(self, rect1, rect2):
        """Wysrodkowuje recty"""
        rect1.center = rect2.center
    
    def draw_menu(self):
        """Draws menu"""
        self.screen.fill(self.settings.menu_color)
        self.screen.blit(self.text, self.text_rect)
        for button in self.buttons:
            if button == self.button_start:
                pygame.draw.rect(self.screen, 'Green', button, 0, 20)
            else:
                pygame.draw.rect(self.screen, 'Red', button, 0, 20)
        self.align_center(self.text_start_rect, self.button_start)
        self.align_center(self.text_quit_rect, self.button_quit)
        self.screen.blit(self.text_start, self.text_start_rect)
        self.screen.blit(self.text_quit, self.text_quit_rect)