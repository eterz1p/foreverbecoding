import math
import pygame
vec = pygame.Vector2

v1 = pygame.Vector2(0, 1)  # Example direction
v2 = pygame.Vector2(-1, 0)  # Another direction (e.g., normal vector)

v3 = vec(4, 0)
v4 = vec(-8, 0)

v3.normalize_ip()
v4.normalize_ip()

print(v3.dot(v4))

cos_theta = v1.dot(v2) / (v1.length() * v2.length())


angle = math.acos(cos_theta)  # Returns angle in radians


print(math.degrees(angle))  # Convert to degrees