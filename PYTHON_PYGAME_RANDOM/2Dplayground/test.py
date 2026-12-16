
import pygame
vec = pygame.math.Vector2


x = vec(0,1)
y = vec(1,0)


def total_force(*forces):
    total_force = vec()
    for force in forces:
        total_force += force
    return total_force

z = total_force(x, y)
print(z)

