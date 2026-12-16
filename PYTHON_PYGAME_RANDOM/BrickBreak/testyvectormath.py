import math
import pygame

v1 = pygame.Vector2(0, 1)  # Example direction
v2 = pygame.Vector2(-1, 0)  # Another direction (e.g., normal vector)

cos_theta = v1.dot(v2) / (v1.length() * v2.length())


angle = math.acos(cos_theta)  # Returns angle in radians


print(math.degrees(angle))  # Convert to degrees