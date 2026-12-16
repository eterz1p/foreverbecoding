import pygame
from random import randint
from settings import Settings
from player import Player
from menuscreen import Menu
from rock import Rock

class Pong:
    """Main class of pong-game"""

    def __init__(self):
        """Initializacja podstawowych rzeczy"""
        pygame.init()
        self.settings = Settings()
        self.game = True

        # Ustawienia ekranu
        self.screen = pygame.display.set_mode((self.settings.screen_width,
            self.settings.screen_height))
        pygame.display.set_caption("Miss a Rock")
        self.clock = pygame.time.Clock()

        # Font do renderowania punktów i życków
        self.points = self.settings.font.render("150", True, 'Black')
        self.point = 0
        self.lives = 3
        self.timer = 0

        self.menu = Menu(self)
        self.rocks = pygame.sprite.Group()
        self.player = Player(self)

    def run_game(self):
        """Głowny loop gry"""
        while self.game:
            self.check_events()
            self.update_screen()
    
    def check_events(self):
        """Sprawdzanie klawiszy"""
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                    self.game = False
            elif event.type == pygame.KEYDOWN:
                self._check_keydown_events(event)
            elif event.type == pygame.KEYUP:
                self._check_keyup_events(event)
            elif event.type == pygame.MOUSEBUTTONDOWN:
                self._mouse_button_press_checker()

    def _check_keydown_events(self, event):
        """Checkes for keydown events"""
        if event.key == pygame.K_d:
            self.player.right = True
        elif event.key == pygame.K_a:
            self.player.left = True
        elif event.key == pygame.K_ESCAPE:
            if self.menu.main_menu == False:
                self.menu.main_menu = True
            elif self.menu.main_menu == True:
                self.menu.main_menu = False

    def rock_spawner(self):
        """Spawnuje kamienie randomowo"""
        while len(self.rocks) <= self.settings.rock_numer:
            rock = Rock(self)
            rock.rect.centerx = randint(10, self.settings.screen_width - 10)
            rock.rect.centery = randint(-4000, 0)
            # Sprawdza czy nie koliduja rectyy
            if not pygame.sprite.spritecollide(rock, self.rocks, True):
                self.rocks.add(rock)
            
    def _check_keyup_events(self, event):
        """Checkes for keydown events"""
        if event.key == pygame.K_d:
            self.player.right = False
        elif event.key == pygame.K_a:
            self.player.left = False

    def _mouse_button_press_checker(self):
        """Sprawdza czy zostal klikniety przycisk i na ktorym buttonie"""
        if self.menu.main_menu:
            mouse_button = pygame.mouse.get_pressed()
            if mouse_button[0] and self.menu.button_start.collidepoint(pygame.mouse.get_pos()):
                self.menu.main_menu = False
            elif mouse_button[0] and self.menu.button_quit.collidepoint(pygame.mouse.get_pos()):
                self.game = False

    def _player_drawing_and_movement(self):
        """Zajmuje sie rysowaniem i updejtowaniem playera"""
        self.player.draw_player()
        self.player.update_player()
        for rock in self.rocks:
            if rock.player_collision():
                self.rocks.remove(rock)
                self.lives -= 1
                if self.lives == 0:
                    self.menu.main_menu = True
                    self.point = 0
                    self.lives = 3
                    self.rocks.empty()

    def _rock_drawing_and_falling(self):
        """Zajmuje sie rysowaniem i updejtowaniem kamienia"""
        for rock in self.rocks:
            rock.draw_rock()
            rock.update_rock()
            if rock.floor_collision():
                self.rocks.remove(rock)
                self.point += 1
                self.timer += 1

    def game_progress(self):
        """Przyspiesza kamienie i zwieksza ich liczbe :D"""
        if self.timer == 60:
            self.settings.rock_speed += 5
            self.settings.rock_numer += 10
            self.timer = 0
                
    def display_points(self):
        """wyswietla punkty"""
        self.points = self.settings.font.render(f"{self.point}", True, 'Black')
        self.screen.blit(self.points, (15, 10))

    def display_lives(self):
        """Wyswietla pozostałe życia"""
        self.live = self.settings.font.render(f"Life: {self.lives}", True, 'Black')
        self.screen.blit(self.live, (675, 10))

    def update_screen(self):
        """Updejtuje screena"""
        if self.menu.main_menu:
            self.menu.draw_menu()
        elif not self.menu.main_menu:
            self.screen.fill(self.settings.bg_color)
            self.clock.tick(self.settings.framerate)
            self.display_points()
            self.display_lives()
            self.rock_spawner()
            self._player_drawing_and_movement()
            self._rock_drawing_and_falling()
            self.game_progress()
        pygame.display.flip()

if __name__ == "__main__":
    pong = Pong()
    pong.run_game()



