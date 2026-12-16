import pygame
vec = pygame.math.Vector2

OBSTACLE_REFLECTION_NORMALS = {'top': vec(0, -1),
                               'bottom': vec(0, 1),
                               'left': vec(-1, 0),
                               'right': vec(1, 0)}

def scale_vector(vector: pygame.math.Vector2, length: int):
        """ Scale a given vector and return a copy of it """
        scaled_vector = vector.copy()
        scaled_vector.scale_to_length(length)
        return scaled_vector

def rotate_and_normalize(vector: pygame.math.Vector2, angle: int):
        """ Rotate and normalize vector and return a copy of it """
        rotated_vector = vector.rotate(angle)
        if rotated_vector.length() > 0:
            rotated_vector.normalize_ip()
        return rotated_vector

def rotate_and_scale(vector: pygame.math.Vector2, angle: int, length: int):
        """ Do both of upper funtions """
        return scale_vector(rotate_and_normalize(vector, angle), length)

def rotate_and_normalize_ip(vector: pygame.math.Vector2, angle: int):
       """ Rotate and normalize vector """
       vector.rotate_ip(angle)
       if vector.length() > 0:
            vector.normalize_ip()

def return_collision_side(object, obstacle):
    """ Returns obstacle collided side """
    # Vector from obstacle to ball
    delta = object.position - obstacle.position
    
    # Calculate overlap on each axis
    x_overlap = (object.rect.width + obstacle.rect.width)/2 - abs(delta.x)
    y_overlap = (object.rect.height + obstacle.rect.height)/2 - abs(delta.y)
    
    # If x_overlap is smaller, we have a horizontal collision
    if x_overlap < y_overlap:
        return "right" if delta.x > 0 else "left"
    # Otherwise, we have a vertical collision
    else:
        return "top" if delta.y < 0 else "bottom"
       