import pygame

def create_surface(height: int, width: int, src_alpha: bool = True):
    if src_alpha:
        return pygame.Surface((width, height), pygame.SRCALPHA)
    return pygame.Surface((width, height))

def rect_from_surface(surface):
    return surface.get_frect()

def create_surface_and_rect(height: int, width: int, src_alpha: bool = True, create_rect: bool = True):
    surf = pygame.Surface((width, height), pygame.SRCALPHA) if src_alpha else pygame.Surface((width, height))
    if create_rect:
        rect = rect_from_surface(surf)
        return surf, rect
    return surf