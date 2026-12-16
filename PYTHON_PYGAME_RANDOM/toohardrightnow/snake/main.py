import pygame
import sys
from settings import Settings
from player import Player


class Snake:
    """Main class of snake-game"""

    def __init__(self):
        """Initializacja podstawowych rzeczy"""
        pygame.init()
        self.settings = Settings()

        # Ustawienia ekranu
        self.screen = pygame.display.set_mode((self.settings.screen_width,
            self.settings.screen_height))
        pygame.display.set_caption("SNAKE")
        self.clock = pygame.time.Clock()
        # Tworzymy alternatywny ekran do rzutowania linii
        # self.drawing_surface = pygame.Surface(self.screen.get_size())

        self.player = Player(self)

    def run_game(self):
        """Głowny loop gry"""
        while True:
            self.check_events()
            self.update_screen()

    def check_events(self):
        """Sprawdzanie klawiszy"""
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                    sys.exit()
            elif event.type == pygame.KEYDOWN:
                self._check_keydown_events(event)
            elif event.type == pygame.KEYUP:
                self._check_keyup_events(event)

    def _check_keydown_events(self, event):
        """Checkes for keydown events"""
        if event.key == pygame.K_d:
            self.player.right = True
        elif event.key == pygame.K_a:
            self.player.left = True
        elif event.key == pygame.K_w:
            self.player.up = True
        elif event.key == pygame.K_s:
            self.player.down = True
        elif event.key == pygame.K_SPACE:
            print(self.player.segments)

    def _check_keyup_events(self, event):
        """Checkes for keydown events"""
        if event.key == pygame.K_d:
            self.player.right = False
        elif event.key == pygame.K_a:
            self.player.left = False
        elif event.key == pygame.K_w:
            self.player.up = False
        elif event.key == pygame.K_s:
            self.player.down = False

    def _update_and_draw_player(self):
         """Zajmuje sie playerem"""
         self.player.update_player()
         self.player.draw_player()

    def _update_and_draw_line(self):
        """Zajmuje sie linia"""
        self.player.get_line()
        self.player.draw_line()

    def update_screen(self):
         """Updejtuje screena"""
         self.screen.fill(self.settings.bg_color)
         self._update_and_draw_player()
         self._update_and_draw_line()
         self.clock.tick(60)
         pygame.display.flip()

if __name__ == "__main__":
    snake = Snake()
    snake.run_game()



