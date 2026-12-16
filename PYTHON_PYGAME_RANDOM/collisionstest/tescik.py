import pygame
import math

def mouse_to_circle_coords(mouse_pos, circle_center, radius):
    """
    Converts the mouse position (x, y) to polar coordinates (angle, radius) 
    relative to a given circle center.

    :param mouse_pos: (x, y) position of the mouse
    :param circle_center: (cx, cy) center of the circle
    :param radius: radius of the circle
    :return: (theta, r) where theta is in radians
    """
    mx, my = mouse_pos
    cx, cy = circle_center

    # Calculate distance from circle center to mouse (r')
    dx = mx - cx
    dy = my - cy
    r_prime = math.sqrt(dx**2 + dy**2)

    # Calculate the angle (theta) using atan2
    theta = math.atan2(dy, dx)  # Angle in radians

    # Normalize radius (optional, to stay within circle bounds)
    r_normalized = min(r_prime, radius)  # Clamp to circle radius

    return theta, r_normalized  # Angle in radians, radius clamped

# Example usage
mouse_pos = (400, 300)  # Assume this comes from pygame.mouse.get_pos()
circle_center = (250, 250)
radius = 100

theta, r = mouse_to_circle_coords(mouse_pos, circle_center, radius)
print(f"Angle (radians): {theta}, Radius: {r}")