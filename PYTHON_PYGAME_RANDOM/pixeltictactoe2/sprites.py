import pygame
from settings import *
from imports import ImportClass as IC

class Sprites(pygame.sprite.Sprite):
    def __init__(self, groups):
        super().__init__(groups)
        
        self.imports = IC()
       
class X(Sprites):
    def __init__(self, pos, groups):
        super().__init__(groups)

        self.image = IC.load_sprite(self.imports.x_path)
        self.rect = self.image.get_frect(center = pos)

class O(Sprites):
    def __init__(self, pos, groups):
        super().__init__(groups)

        self.image = IC.load_sprite(self.imports.o_path)
        self.rect = self.image.get_frect(center = pos)

class Scratch(Sprites):
    def __init__(self, pos, sprite_list, groups):
        super().__init__(groups)

        self.sprite_list = sprite_list
        self.image = self.sprite_list[0]
        self.rect = self.image.get_frect(center = pos)
        self.animation = True
        self.current_sprite = 0
        self.scratch_speed = SCRATCH_SPEED

    def update(self, dt):
        if self.animation:
            self.current_sprite += dt * self.scratch_speed
            self.image = self.sprite_list[int(self.current_sprite) % len(self.sprite_list)]
            if int(self.current_sprite) >= len(self.sprite_list):
                self.animation = False
                self.image = self.sprite_list[len(self.sprite_list) - 1]