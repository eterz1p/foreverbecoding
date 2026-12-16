import pygame
import numpy as np
import pygame.surfarray as surfarray

pygame.init()
screen = pygame.display.set_mode((500, 500))

# Create a surface and fill it with white
surface = pygame.Surface((100, 100))
surface.fill((255, 255, 255))

# Convert the surface to a NumPy array and modify it
arr = surfarray.array3d(surface)
arr[:, :, 0] = 222  # Set red channel to max
arr[:, :, 1] = 40    # Remove green
arr[:, :, 2] = 50    # Remove blue

# Apply changes back to the surface
surfarray.blit_array(surface, arr)

# Display on screen
screen.blit(surface, (200, 200))
pygame.display.flip()

# Wait before quitting
pygame.time.delay(2000)
pygame.quit()