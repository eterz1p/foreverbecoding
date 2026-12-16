import sys
import pygame
from character import Character
from bullet import Bullet

pygame.init()

class Game:
    """Main class to manage the game"""
    def __init__(self):
        #screen settings
        self.screen_width = 1200
        self.screen_height = 800
        self.bg_color = (66, 164, 245)
        self.framerate = pygame.time.Clock()

        #create screen and set caption
        self.screen = pygame.display.set_mode(
            (self.screen_width, self.screen_height))
        pygame.display.set_caption("GRA")

        #initialaze the modules
        self.bullet = Bullet(self.screen)
        self.character = Character(self.screen, self.bullet)

    def run(self):
        """run main game loop"""
        while True:
            self._check_events()
            self.character.move_char()
            self.bullet.move()
            self._update_screen()
            self.framerate.tick(60)

    def _check_events(self):
        """checks game events"""
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                sys.exit()
            elif event.type == pygame.KEYDOWN:
                self._movement_checker_keydown(event)
            elif event.type == pygame.KEYUP:
                self._movement_checker_keyup(event)
     
    def _movement_checker_keydown(self, event):
        """checks for movement keypress"""
        if event.key == pygame.K_d:
            self.character.movement_right = True
        elif event.key == pygame.K_a:
            self.character.movement_left = True
        elif event.key == pygame.K_w:
            self.character.movement_up = True
        elif event.key == pygame.K_s:
            self.character.movement_down = True
        elif event.key == pygame.K_SPACE:
            self.bullet.start_fly()

    def _movement_checker_keyup(self, event):
        """chcecks for movement key relese"""
        if event.key == pygame.K_d:
            self.character.movement_right = False
        elif event.key == pygame.K_a:
            self.character.movement_left = False
        elif event.key == pygame.K_w:
            self.character.movement_up = False
        elif event.key == pygame.K_s:
            self.character.movement_down = False
        elif event.key == pygame.K_SPACE:
            self.bullet.stop_fly()

    def _update_screen(self):
        """updates screen"""
        self.screen.fill(self.bg_color)
        self.character.draw()
        self.bullet.draw()
        pygame.display.flip()

if __name__ == "__main__":
    game = Game()
    game.run()
