import sys
import pygame
from settings import Settings
from ship import Ship
from bullet import Bullet
from alien import Alien

class AlienInvasion:
    """Class to manage game assets and behaviours"""

    def __init__(self):
        """initialaze the game and create game resources"""
        pygame.init()
        self.settings = Settings()

        self.screen = pygame.display.set_mode(
            (self.settings.screen_width, self.settings.screen_height))
        pygame.display.set_caption('Alien Invasion')

        self.ship = Ship(self)
        self.bullets = pygame.sprite.Group()
        self.aliens = pygame.sprite.Group()

        self._create_fleet()

        self.clock = pygame.time.Clock()

    def run_game(self):
        """Starts main loop for the game"""
        while True:
            self.check_events()
            self.ship.update()
            self.update_bullets()
            self._update_aliens()
            self.update_screen()
            self.clock.tick(60)

    def check_events(self):
        """Responds to keypresses and mouse clicks"""
        for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    sys.exit()
                elif event.type == pygame.KEYDOWN:
                    self._check_keydown_events(event)
                elif event.type == pygame.KEYUP:
                    self._check_keyup_events(event)
                     

    def _check_keydown_events(self, event):
        """Checkes for keydown events"""
        if event.key == pygame.K_RIGHT or event.key == ord('d'): 
                self.ship.moving_right = True
        elif event.key == pygame.K_LEFT or event.key == ord('a'):
                self.ship.moving_left = True
        elif event.key == pygame.K_q:
             sys.exit()
        elif event.key == pygame.K_SPACE:
             self._fire_bullet()

    def _check_keyup_events(self, event):
        if event.key == pygame.K_RIGHT or event.key == ord('d'): 
                self.ship.moving_right = False
        elif event.key == pygame.K_LEFT or event.key == ord('a'):
                self.ship.moving_left = False

    def _fire_bullet(self):
         """Creates a new bullet and adds it to a bullet group"""
         if len(self.bullets) < self.settings.bullets_allowed:
            new_bullet = Bullet(self)
            self.bullets.add(new_bullet)

    def _create_fleet(self):
        """Creates a fleet"""
        alien = Alien(self)
        alien_width, alien_height = alien.rect.size

        current_x, current_y = alien_width, alien_height
        while current_y < (self.settings.screen_height - 3 * alien_height):
            while current_x < (self.settings.screen_width - 2 * alien_width):
                self._create_alien(current_x, current_y)
                current_x += 2 * alien_width

            # Finished a row: reset x value, increment y value.
            current_x = alien_width
            current_y += 2 * alien_height

    def _create_alien(self, x_position, y_position):
         """Creates aliens"""
         new_alien = Alien(self)
         new_alien.x = x_position
         new_alien.rect.x = x_position
         new_alien.rect.y = y_position
         self.aliens.add(new_alien)

    def _check_fleet_edges(self):
         """Checks if fleet touched the edges of the screen"""
         for alien in self.aliens.sprites():
              if alien.check_edges():
                   self._change_fleet_direction()
                   break
                   
    def _change_fleet_direction(self):
         """Changes the value of fleet direction and drops it down"""
         for alien in self.aliens.sprites():
              alien.rect.y += self.settings.fleet_drop_speed
         self.settings.fleet_direction *= -1

    def _update_aliens(self):
         """Updates alien position"""
         self._check_fleet_edges()
         self.aliens.update()

         # Look for alien-ship collisions
         if pygame.sprite.spritecollideany(self.ship, self.aliens):
              print("Ship hit!!!")

    def _check_bullet_alien_collision(self):
         """Chkecks if bullet hit the alien and after wiping fleet creates new one"""          
         collisions = pygame.sprite.groupcollide(
               self.bullets, self.aliens, True, True)
         if not self.aliens:
              # Destroys existing bullets and creates new fleet
              self.bullets.empty()
              self._create_fleet()

    def update_screen(self):
         """updates screen"""
         self.screen.fill(self.settings.bg_color)
         for bullet in self.bullets.sprites():
              bullet.draw_bullet()             
         self.ship.blitme()
         self.aliens.draw(self.screen)
         pygame.display.flip()

    def update_bullets(self):
         """updates bullets"""
         self.bullets.update()
         #deletes disapeard bullets
         for bullet in self.bullets.copy():
                 if bullet.rect.bottom <= 0:
                      self.bullets.remove(bullet)
         self._check_bullet_alien_collision()

if __name__ == '__main__':
    #Make a game instance and run the game
    ai = AlienInvasion()
    ai.run_game()