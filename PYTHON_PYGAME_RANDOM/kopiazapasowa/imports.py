from settings import *
from typing import List

class ImportClass():
    def __init__(self):

        self.x_path = join('images', 'x.png')
        self.o_path = join('images', 'o.png')

    @staticmethod
    def load_sprite(file):
        image = pygame.image.load(file).convert_alpha()
        return image
    
    @staticmethod
    def load_multiple_sprites(number_of_sprites: int, folder: str, folder_two: str, angle=0, rotation=False, enlarge=False) -> List[pygame.Surface]:
        sprites = []
        for x, y in enumerate(range(number_of_sprites)):
            image = pygame.image.load(join(f'{folder}', f'{folder_two}', f'{x}.png')).convert_alpha()
            if rotation and not enlarge:
                image = pygame.transform.rotate(image, angle)
                sprites.append(image)
            elif rotation and enlarge:
                image = pygame.transform.scale_by(image, (1.3, 1))
                image = pygame.transform.rotate(image, angle)
                sprites.append(image)
            else:
                sprites.append(image)
        return sprites
    
