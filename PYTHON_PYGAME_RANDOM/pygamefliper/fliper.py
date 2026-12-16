import sys
import pygame
from random import randint
from settings import Settings
from ninja import Ninja
from sprites import Sprites
from shuriken import Shuriken
from block import Block
from stars import Stars
from rain import Drops

class Game:
    """main game class"""

    def __init__(self):
        """tworzymy historie tutaj"""
        pygame.init()
        self.sprites = Sprites()
        self.settings = Settings()
        self.framerate = pygame.time.Clock()
        self.gwiazdki = []
        self.gwiazdki_left = []
        self.stars = []

        self.screen = pygame.display.set_mode((self.settings.screen_width,
            self.settings.screen_height))
        pygame.display.set_caption("2D Ninja")

        self.ninja = Ninja(self)
        self.drop = Drops(self) #tymaczsowe maybe
        self.blocks = pygame.sprite.Group()
        self.drops = pygame.sprite.Group() #deszcz
 
        self.create_floor()
        self.create_stars()

    def run(self):
        """Głowna pętla gry"""
        while True:
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    sys.exit()
                elif event.type == pygame.KEYDOWN:
                    self._key_input_checker_down(event)
                elif event.type == pygame.KEYUP:
                    self._key_input_checker_up(event)
            self.add_rain_drop()
            self._update_screen()
            self.framerate.tick(self.settings.framerate)

    def _key_input_checker_down(self, event):
        """zajmuje sie sprawdzaniem klawiczy wcisniecie"""
        if event.key == pygame.K_d:
            self.ninja.move_right = True
        elif event.key == pygame.K_a:
            self.ninja.move_left = True
        elif event.key == pygame.K_LSHIFT:
            self.settings.char_speed = 10
        elif event.key == pygame.K_SPACE:
            self.ninja.jump = True
        elif event.key == pygame.K_q:
            self.shuriken_throw()
            print(len(self.drops))

    def _key_input_checker_up(self, event):
        """sprawdzanie klawiczy odcisniecie"""
        if event.key == pygame.K_d:
            self.ninja.move_right = False
        elif event.key == pygame.K_a:
            self.ninja.move_left = False
        elif event.key == pygame.K_LSHIFT:
            self.settings.char_speed = 5
        elif event.key == pygame.K_SPACE:
            self.ninja.jump = False

    def add_rain_drop(self):  #test deszcz
        """Dodaje dropa na ekran"""
        while len(self.drops) <= 30:
            drop = Drops(self)
            los_x = randint(0, self.settings.screen_width)
            los_y = randint(-1000, -100)
            drop.rect.x = los_x
            drop.rect.y = los_y
            self.drops.add(drop)

    def update_rain(self):  #test deszcz
        self.drops.update()
        for drop in self.drops.sprites():
            if drop.check_floor():
                pos = drop.rect
                self.drops.remove(drop)
                self.drop.draw_splash(pos)

    def create_stars(self):
        """Rozmieszcza losowo gwiazki na niebie"""
        while len(self.stars) <= 20:
            random_x = randint(0, self.settings.screen_width)
            random_y = randint(0, self.settings.screen_height // 2)
            self._add_stars(random_x, random_y)

    def _add_stars(self, random_x, random_y):
        """dodaje gwiazdy do listy"""
        star = Stars(self)
        star.rect.x = random_x
        star.rect.y = random_y
        self.stars.append(star)
         
    def create_floor(self):
        """rozmieszcza blocki"""
        block = Block(self)
        block_height, block_width = block.rect.height, block.rect.width
        current_y = self.settings.screen_height - block_height
        current_x = 0

        while current_x < self.settings.screen_width:
            self._add_blocks(current_x, current_y)
            current_x += block_width   

    def _add_blocks(self, current_x, current_y):              
        """dodaje blocki w wyznaczone miejsca"""
        block = Block(self)
        block.rect.x = current_x
        block.rect.y = current_y
        self.blocks.add(block)

    def shuriken_throw(self):
        """Rzuca shurikenem"""
        if self.ninja.ninja_orientation == "Right":
            gwiazdka = Shuriken(self)
            self.gwiazdki.append(gwiazdka)
        if self.ninja.ninja_orientation == "Left":
            gwiazdka = Shuriken(self)
            self.gwiazdki_left.append(gwiazdka)
   
    def _update_screen(self):
        """Zajmuje sie updejtem ekranu"""
        self.screen.fill(self.settings.screen_color) 
        for star in self.stars:
            star.draw_star()
        self.screen.blit(self.sprites.moon_image, self.sprites.moon_rect)
        self.drops.draw(self.screen)
        self.update_rain()
        self.blocks.draw(self.screen)
        self.ninja.move()
        self.ninja.draw()
        for gwiazdka in self.gwiazdki:
            gwiazdka.update()
            gwiazdka.draw_shuriken()
        for gwiazdka in self.gwiazdki_left:
            gwiazdka.update_left()
            gwiazdka.draw_shuriken()
        pygame.display.flip()

if __name__ == "__main__":
    game = Game()
    game.run()





        