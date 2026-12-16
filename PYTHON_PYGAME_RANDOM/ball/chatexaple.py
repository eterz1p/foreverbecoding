import pygame
from pygame import Vector2

pygame.init()
screen = pygame.display.set_mode((800, 600))
clock = pygame.time.Clock()

position = Vector2(400, 300)  # Center of screen

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
    
    screen.fill((0, 0, 0))
    pygame.draw.circle(screen, (255, 255, 255), (int(position.x), int(position.y)), 10)
    pygame.display.flip()
    clock.tick(60)