import pygame
import sys
from settings import Settings
from player import Player
from map import Map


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

        # Storuje recty grida
        self.grid_rects = [[], [], [], [], [], [], [], [], [], [], [], [], [], [], [], []]
        self.grid()

        # Import Playera i mapy do plantowania jedzenia
        self.map = Map(self)
        self.player = Player(self)

        # Zabawa z tickami
        self.movement_tick = pygame.event.custom_type()
        pygame.time.set_timer(self.movement_tick, self.settings.game_speed, 0)

    def run_game(self):
        """Głowny loop gry"""
        while True:
            self.check_events()
            self.update_screen()
            if self.player.player_die():
                self.player.body_rects = []
                self.player.body = []
                self.player.rect = self.player.start_pos
                self.player.x = 7
                self.player.y = 7
                self.map.grid_cleaner()
                self.map.timer = 0
                self.player.move = ""

    def check_events(self):
        """Sprawdzanie klawiszy"""
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                    sys.exit()
            elif event.type == pygame.KEYDOWN:
                self.keydown_checker(event)
            elif event.type == self.movement_tick:
                self.player.movement()
           
    def keydown_checker(self, event):
        """Chcecks for keydown events"""
        if event.key == pygame.K_d:
            if self.player.move != "LEFT":
                self.player.move = "RIGHT"
        elif event.key == pygame.K_a:
            if self.player.move != "RIGHT":
                self.player.move = "LEFT"
        elif event.key == pygame.K_w:
            if self.player.move != "DOWN":
                self.player.move = "UP"
        elif event.key == pygame.K_s:
            if self.player.move != "UP":
                self.player.move = "DOWN"

    def update_screen(self):
         """Updejtuje screena"""
         self.screen.fill(self.settings.bg_color)
         self.grid()
         self.player.draw_player()
         self.player.draw_body()
         self.map.random_placer()
         self.map.generate_map()
         if self.player.player_eat():
            self.map.timer = 0
            self.map.grid_cleaner()
            self.player.body.append(1)    
         self.clock.tick(self.settings.framerate)
         pygame.display.flip()

    def highlight_rect(self): # CHWILOWO NIE UZYWANA
         """Podswietla najechany myszka rect"""
         for x in range(len(self.grid_rects)):
              for y in range(len(self.grid_rects[x])):
                   if pygame.Rect.collidepoint(self.grid_rects[x][y], pygame.mouse.get_pos()):
                        pygame.draw.rect(self.screen, 'black', self.grid_rects[x][y])
                        
    def grid(self):
         """Rysuje grida na ekranie i appenduje do listy staty rectów"""
         grix_x = 0
         grid_y = 0
         blockSize = 50
         for x in range(self.settings.screen_width // 50):
              for y in range(self.settings.screen_height // 50):
                   rect = pygame.Rect(
                        grix_x + x*blockSize, grid_y + y*blockSize,
                        blockSize, blockSize
                   )
                   pygame.draw.rect(self.screen, 'black', rect, 1)
                   if len(self.grid_rects[x]) < 16:
                        self.grid_rects[x].append(rect)
                        
if __name__ == "__main__":
    snake = Snake()
    snake.run_game()



