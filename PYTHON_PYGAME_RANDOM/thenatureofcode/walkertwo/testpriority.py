import pygame
import math

pygame.init()
window = pygame.display.set_mode((500, 500))
font = pygame.font.SysFont(None, 40)
clock = pygame.time.Clock()
cpt = window.get_rect().center
print(cpt)
angle = 0
radius = 100

run = True
while run:
    clock.tick(60)
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            run = False  


    # solution 1
    #angle_rad = math.radians(angle)
    #pt_x = cpt[0] + radius * math.sin(angle_rad)
    #pt_y = cpt[1] - radius * math.cos(angle_rad)    
    
    # solution 2
    vec = pygame.math.Vector2(0, -radius).rotate(angle)
    pt_x, pt_y = cpt[0] + vec.x, cpt[1] + vec.y
    # print(cpt[0], cpt[1])
    # print(pt_x)

    vector = pygame.math.Vector2(pt_x - cpt[0], pt_y - cpt[1])
    # print((pt_x - cpt[0]), (pt_y - cpt[1]))
    vector.scale_to_length(vector.length() * 1.8)
    new_point = (cpt[0] + vector.x, cpt[1] + vector.y)

    vec.scale_to_length(vec.length() * 2)
    newest_point = (cpt[0] + vec.x, cpt[1] + vec.y)

  
    wiktor = pygame.math.Vector2(20, 30)
    pygame.draw.line(window, 'blue', (0,0), (20,30))



    angle += 1     
    if angle >= 360:
        angle = 0

    window.fill((255, 255, 255))
    pygame.draw.circle(window, (0, 0, 0), cpt, radius, 2)
    pygame.draw.line(window, (0, 0, 255), cpt, (pt_x, pt_y), 2)
    pygame.draw.line(window, (0, 0, 255), cpt, (cpt[0], cpt[1]-radius), 2)
    text = font.render(str(angle), True, (255, 0, 0))
    window.blit(text, text.get_rect(center = cpt))
    pygame.draw.circle(window, 'red',newest_point, 5)
    pygame.draw.circle(window, 'blue', wiktor, 5)
    pygame.draw.line(window, 'blue', (0,0), (20,30))
    pygame.display.flip()

pygame.quit()
exit()
