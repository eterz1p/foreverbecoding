import pygame
from random import randint
vec = pygame.math.Vector2

class Particle:
    def __init__(self, pos, color):
        
        self.size = randint(1, 10)
        self.color = pygame.Color(color)
        self.color.a = randint(0, 100)


        self.surf = pygame.surface.Surface((self.size, self.size), pygame.SRCALPHA)
        self.surf.fill(self.color)

        self.rect = self.surf.get_rect(center = pos)

    def draw(self, window):
        window.blit(self.surf, self.rect)

    def update(self):
        pass

class ParticleHandler:
    def __init__(self):
        
        self.Particles = []

    def create_particles(self, pos, color):
        for x in range(randint(5, 20)):
            self.Particles.append(Particle(pos, color))

    def update_particles(self):
        pass

    def draw_particles(self, window):
        for particle in self.Particles:
            particle.draw(window)


        
        