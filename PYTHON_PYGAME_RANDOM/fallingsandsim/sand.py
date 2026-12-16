import pygame
import numpy as np

class Particle:
    def __init__(self, row ,col):

        self.row = row
        self.col = col

class Sand(Particle):
    def __init__(self, row, col):
        super().__init__(row, col)

        self.color = 'yellow'

class Main:
    def __init__(self):
        
        pass