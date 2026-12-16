import pygame

class Sprites:
    """Class to manage game sprites"""
    def __init__(self):
        self.value = 0 # Liczba do rotowania spritami chodzenia
        self.fall_value = 0
        self.timer = 0 # Value do spowolnienia animacji przy 60 klatkach

        #idle left and right side
        self.ninja_sprites_transformed = []
        self.ninja_sprites_transformed_r = []

        #falldown left and right side
        self.ninja_fall_sprites_left = []
        self.ninja_fall_sprites_right = []

        # Shuriken sprites
        self.shuriken = []
        
        #ogarnia księzyca
        self.moon_image = pygame.image.load('images/nightsky/Moon.png')
        self.moon_image = pygame.transform.scale(self.moon_image, (150, 150))
        self.moon_rect = self.moon_image.get_rect()
        self.moon_rect.x = 10
        self.moon_rect.y = 10

        self.shuriken_list =[
            pygame.image.load('images/shuriken/shuriken000.png'),
            pygame.image.load('images/shuriken/shuriken001.png')
        ]

        self.ninja_sprites = [
            pygame.image.load('images/MN_NINJA_Idle_000.png'),
            pygame.image.load('images/MN_NINJA_Idle_001.png'),
            pygame.image.load('images/MN_NINJA_Idle_002.png'),
            pygame.image.load('images/MN_NINJA_Idle_003.png'),
            pygame.image.load('images/MN_NINJA_Idle_004.png'),
            pygame.image.load('images/MN_NINJA_Idle_005.png'),
            pygame.image.load('images/MN_NINJA_Idle_006.png'),
            pygame.image.load('images/MN_NINJA_Idle_007.png'),
            pygame.image.load('images/MN_NINJA_Idle_008.png'),
            pygame.image.load('images/MN_NINJA_Idle_009.png'),
            pygame.image.load('images/MN_NINJA_Idle_010.png'),
            pygame.image.load('images/MN_NINJA_Idle_011.png')
        ]

        self.ninja_fall_sprites = [
            pygame.image.load('images/ninjafall/MN_NINJA_JumpFall_000.png'),
            pygame.image.load('images/ninjafall/MN_NINJA_JumpFall_001.png'),
            pygame.image.load('images/ninjafall/MN_NINJA_JumpFall_002.png'),
            pygame.image.load('images/ninjafall/MN_NINJA_JumpFall_003.png'),
            pygame.image.load('images/ninjafall/MN_NINJA_JumpFall_004.png')
        ]

        self.stars_sprites = [
            pygame.image.load('images/nightsky/star1.png'),
            pygame.image.load('images/nightsky/star2.png'),
            pygame.image.load('images/nightsky/star3.png'),
            pygame.image.load('images/nightsky/star4.png')
        ]

        self.splash_sprites = [
            pygame.image.load('images/rain/splash1.png'),
            pygame.image.load('images/rain/splash2.png'),
            pygame.image.load('images/rain/splash3.png')
        ]

        # Transformuje sprite idle na mniejsze lewostronne i prawo stronne
        for index, sprite in enumerate(self.ninja_sprites):
            sprite = pygame.transform.scale(self.ninja_sprites[index], (150, 150))
            self.ninja_sprites_transformed.append(sprite)

        for index, sprite in enumerate(self.ninja_sprites):
            sprite = pygame.transform.scale(self.ninja_sprites[index], (150, 150))
            sprite = pygame.transform.flip(sprite, True, False)
            self.ninja_sprites_transformed_r.append(sprite)
        
        # Transformuje sprite falldown na mniejsze lewostronne i prawostronne
        for index, sprite in enumerate(self.ninja_fall_sprites):
            sprite = pygame.transform.scale(self.ninja_fall_sprites[index], (150, 150))
            self.ninja_fall_sprites_left.append(sprite)

        for index, sprite in enumerate(self.ninja_fall_sprites):
            sprite = pygame.transform.scale(self.ninja_fall_sprites[index], (150, 150))
            sprite = pygame.transform.flip(sprite, True, False)
            self.ninja_fall_sprites_right.append(sprite)

        for index, sprite in enumerate(self.shuriken_list):
            sprite = pygame.transform.scale(self.shuriken_list[index], (64, 64))
            self.shuriken.append(sprite)



        


           
           
           
          

        

