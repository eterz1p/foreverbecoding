import sys
import pygame

pygame.init()

screen = pygame.display.set_mode((1200, 800))
pygame.display.set_caption("Platformer")
framerate = pygame.time.Clock()
rgb = (66, 164, 245)
screen_rect = screen.get_rect()
char = pygame.image.load('images/char.bmp')
char_rect = char.get_rect()
char_rect.center = screen_rect.center
img_size = (50, 50)
char = pygame.transform.scale(char, img_size)




while True:
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            sys.exit()
        if event.type == pygame.MOUSEBUTTONDOWN:
            mouse_pos = pygame.mouse.get_pos()
            print(mouse_pos)
            char_rect = mouse_pos
            

    screen.fill(rgb)
    screen.blit(char, char_rect)
    pygame.display.flip()
    framerate.tick(60)
    