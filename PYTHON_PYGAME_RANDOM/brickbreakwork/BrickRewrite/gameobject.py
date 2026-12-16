import pygame
from settings import *
vec = pygame.math.Vector2

class GameObject:
    def __init__(self, size: tuple[int, int], color: tuple[int, int, int], position: pygame.math.Vector2):
        
        # main params
        self.size = size
        self.color = color
        self.position = vec(position)
        self.velocity = vec()
        self.acceleration = vec()

        # crate surf and rect
        self.surf = self._create_surface()
        self.rect = self.surf.get_rect()

        # state tracking
        self.is_colliding = False
        self.last_position_without_collision = self.position.copy()

    def _create_surface(self):
        surf = pygame.surface.Surface((self.size[0], self.size[1]))
        surf.fill(self.color)
        return surf
    
    def object_velocity_length(self):
        return self.velocity.length()
    
    def object_update_rect(self):
        self.rect.center = self.position

    def update(self):
        pass

    def handle_collision(self):
        pass

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def object_velocity_update(self):
        self.velocity += self.acceleration

    def object_position_update(self):
        self.position += self.velocity

    def object_reset_velocity(self):
        self.velocity *= 0

    def object_reset_acceleration(self):
        self.acceleration *= 0

    def object_check_collision(self, other):
        return self.rect.colliderect(other.rect)
