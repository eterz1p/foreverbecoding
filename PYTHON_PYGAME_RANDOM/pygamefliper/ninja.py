import pygame

class Ninja:
    """Classa opisująca ninje"""
    
    def __init__(self, main_file):
        """Ladujemy obrazek ninjy i jego ustawienia"""
        self.sprites = main_file.sprites
        self.screen = main_file.screen #dzieki temu mamy dostep do screena w klasie ninja 
        self.settings = main_file.settings #dzieki temu mamy dostep do settingsow w klasie ninja ktore sa ciagniete z glownego pliku
        self.screen_rect = main_file.screen.get_rect() #dzieki temu mamy wymiary ekranu w tej klasie bo bierzemuy je z glownego pliku

        # Ładujemy obrazek i zwracamy jego rect i transformatujemy go na mniejszy rozmiar
        self.image = pygame.image.load('images/MN_NINJA_Idle_000.png')
        self.image = pygame.transform.scale(self.image, (150, 150))
        self.rect = self.image.get_rect()
        # centruje postac na srodku ekranu ale nie wiem jak
        self.rect.center = self.screen_rect.center

        # Flagi movementu
        self.move_right = False
        self.move_left = False
        self.jump = False
        self.ninja_fall = None
        self.ninja_orientation = "Right"
        self.GRAVITY = True

    def draw(self):
        """Drawuje postac na ekran"""
        if self.sprites.fall_value >= len(self.sprites.ninja_fall_sprites_left):
            self.sprites.fall_value = 0
        if self.sprites.value >= len(self.sprites.ninja_sprites_transformed_r):
            self.sprites.value = 0
        if self.ninja_orientation == "Right" and self.ninja_fall == False:
            sprite = self.sprites.ninja_sprites_transformed_r[self.sprites.value]
            self.screen.blit(sprite, self.rect)
            if self.sprites.timer == 1:
                self.sprites.value += 1
                self.sprites.timer = 0
            else:
                self.sprites.timer += 1
        if self.ninja_orientation == "Left" and self.ninja_fall == False:
            sprite = self.sprites.ninja_sprites_transformed[self.sprites.value]
            self.screen.blit(sprite, self.rect)
            if self.sprites.timer == 1:
                self.sprites.value += 1
                self.sprites.timer = 0
            else:
                self.sprites.timer += 1
        if self.ninja_fall and self.ninja_orientation == "Right":
            sprite = self.sprites.ninja_fall_sprites_right[self.sprites.fall_value]
            self.screen.blit(sprite, self.rect)
            if self.sprites.timer == 1:
                self.sprites.fall_value +1
                self.sprites.timer = 0
            else:
                self.sprites.timer += 1
        if self.ninja_fall and self.ninja_orientation == "Left":
            sprite = self.sprites.ninja_fall_sprites_left[self.sprites.fall_value]
            self.screen.blit(sprite, self.rect)
            if self.sprites.timer == 1:
                self.sprites.fall_value +1
                self.sprites.timer = 0
            else:
                self.sprites.timer += 1


    def move(self):
        """Kontrola postaci"""
        if self.move_right and self.rect.right < self.screen_rect.right:
            self.rect.x += self.settings.char_speed
            self.ninja_orientation = "Right"
        if self.move_left and self.rect.left > self.screen_rect.left:
            self.rect.x -= self.settings.char_speed
            self.ninja_orientation = "Left"
        if self.jump:
            self.rect.y -= self.settings.char_jump
        if self.GRAVITY and self.rect.bottom < 735:
            x = self.rect.bottom
            self.rect.y += self.settings.gravity_value
            if self.rect.bottom > x and self.rect.bottom != 735 and self.jump == False:
                self.ninja_fall = True
            else:
                self.ninja_fall = False
            
            
            
