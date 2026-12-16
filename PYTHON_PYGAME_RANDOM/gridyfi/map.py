import pygame
from random import randint
from player import Player

class Map:
    """Proba stworzenia klasy tile-mapy"""
    def __init__(self, main_file):
        """Inicalizajca itemsów z main file"""

        self.screen = main_file.screen
        self.grid_rects = main_file.grid_rects

        self.rect = None
        self.timer = 0
        self.body_rects = []

        self.map = [
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
    ]
        
    def generate_map(self):
        """Generuje mape"""
        for x in range(len(self.map)):
            for y in range(len(self.map[x])):
                if self.map[x][y] == 1:
                    pygame.draw.rect(self.screen, 'red', self.grid_rects[x][y])
                    self.rect = self.grid_rects[x][y]

    def random_placer(self):
        """Randomowo stawia jedynke gdzies na mapie"""
        if self.timer == 0:
            placed = False
            while not placed:
                x = randint(0, 15)
                y = randint(0, 15)
                for rect in self.body_rects:
                    if pygame.Rect.colliderect(rect, self.grid_rects[x][y]):
                        break
                else:
                    self.map[x][y] = 1
                    placed = True
        self.timer += 1

    def grid_cleaner(self):
        """Czysci grida po kolizjii"""
        for x in range(len(self.map)):
            for y in range(len(self.map[x])):
                if self.map[x][y] == 1:
                    self.map[x][y] = 0


            


        