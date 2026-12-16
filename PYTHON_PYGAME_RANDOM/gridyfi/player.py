import pygame

class Player:
    """Player class"""
    def __init__(self, main_file):
        """Inicjalizacja itemsów"""
        self.screen = main_file.screen
        self.grid = main_file.grid_rects
        self.map = main_file.map

        # Sets player staring point
        self.x = 7
        self.y = 7
        self.rect = pygame.Rect(self.grid[self.x][self.y])

        self.start_pos = pygame.Rect(self.grid[7][7])

        self.move = ""

        # Body parts list
        self.body = []
        self.body_rects = []

    def draw_player(self):
        """Drawuje playersa"""
        pygame.draw.rect(self.screen, 'green', self.rect)
        self.map.body_rects = self.body_rects

    def draw_body(self):
        """Drawuje body węza"""
        for x in self.body_rects:
            pygame.draw.rect(self.screen, 'green', x)

    def _body_movement(self):
        """Funkcja zmieniajaca body węza"""
        if len(self.body) > 0:
                self.body_rects.insert(0, self.rect)
                while len(self.body_rects) > len(self.body):
                    self.body_rects.pop()

    def movement(self):
        """Poruszanie po gridzie"""
        if self.move == "UP" and self.y > 0:
            self._body_movement()
            self.rect = pygame.Rect(self.grid[self.x][self.y-1])
            self.x = self.x
            self.y = self.y-1
        elif self.move == "DOWN" and self.y < (len(self.grid) - 1):
            self._body_movement()
            self.rect = pygame.Rect(self.grid[self.x][self.y+1])
            self.x = self.x
            self.y = self.y+1
        elif self.move == "RIGHT" and self.x < (len(self.grid) - 1):
            self._body_movement()
            self.rect = pygame.Rect(self.grid[self.x+1][self.y])
            self.x = self.x+1
            self.y = self.y
        elif self.move == "LEFT" and self.x > 0:
            self._body_movement()
            self.rect = pygame.Rect(self.grid[self.x-1][self.y])
            self.x = self.x-1
            self.y = self.y
        elif self.move == "":
            pass

    def player_eat(self):
        """Detekcja kolizji playera z jedzeniem"""
        return pygame.Rect.colliderect(self.rect, self.map.rect)
    
    def player_die(self):
        """Detekcja kolizji playera z ciałem"""
        for part in self.body_rects:
            if pygame.Rect.colliderect(self.rect, part):
                return True
        return False


