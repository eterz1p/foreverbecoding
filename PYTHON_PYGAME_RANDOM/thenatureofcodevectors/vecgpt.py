import pygame
from pygame.math import Vector2

# Initialize Pygame
pygame.init()
screen = pygame.display.set_mode((800, 600))
clock = pygame.time.Clock()

# Create a position vector for the rectangle
pos = Vector2(100, 100)  
# Create a velocity vector
vel = Vector2(3, 2)      

running = True
while running:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False

    # Update position by adding velocity
    pos += vel

    # Wrap around screen edges
    if pos.x > 800: pos.x = 0
    if pos.x < 0: pos.x = 800
    if pos.y > 600: pos.y = 0
    if pos.y < 0: pos.y = 600

    # Drawing
    screen.fill((30, 30, 30))  # Clear screen
    pygame.draw.rect(screen, (255, 0, 0), (pos.x, pos.y, 50, 50))
    pygame.display.flip()
    clock.tick(60)

pygame.quit()