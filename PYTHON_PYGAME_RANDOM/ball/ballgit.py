Since pygame.Rect is supposed to represent an area on the screen, a pygame.Rect object can only store integral data.

The coordinates for Rect objects are all integers. [...]

If you want to store object positions with floating point accuracy, you have to store the location of the object in separate variables respectively attributes and to synchronize the pygame.Rect object.

Create variables for the position, speed, acceleration the ball. Also add a variable for the friction (1 means no friction) and the maximum speed:

ball_rect = ball.get_rect(center = surf_center)
ball_pos = list(ball_rect.center)
speed = [0, 0]
accel = [0.1, 0.1]
max_speed = 10
friction = 0.99
When a button is pressed the speed changes depending on the acceleration and friction:

keys = pygame.key.get_pressed()
dx = keys[pygame.K_RIGHT] - keys[pygame.K_LEFT]
dy = keys[pygame.K_DOWN] - keys[pygame.K_UP]
        
speed[0] = speed[0] * friction + accel[0] * dx
speed[1] = speed[1] * friction + accel[1] * dy
Limit the speed by the maximum speed:

speed[0] = max(-max_speed, min(max_speed, speed[0]))
speed[1] = max(-max_speed, min(max_speed, speed[1]))
Move the ball depending on the speed:

ball_pos[0] += speed[0]
ball_pos[1] += speed[1]
ball_rect.center = round(ball_pos[0]), round(ball_pos[1])
Be careful when bouncing the ball from the walls (see Sometimes the ball doesn't bounce off the paddle in pong game):

border_rect = screen.get_rect()
if not border_rect.contains(ball_rect):
    if ball_rect.left < 0 or ball_rect.right > width:
        speed[0] = -speed[0]
    if ball_rect.top < 0 or ball_rect.bottom > height:
        speed[1] = -speed[1]
    border_rect.clamp_ip(border_rect)
    ball_pos = list(ball_rect.center)
Complete application loop:

def main():
    # [...]
    
    ball_rect = ball.get_rect(center = surf_center)
    ball_pos = list(ball_rect.center)
    speed = [0, 0]
    accel = [0.1, 0.1]
    max_speed = 10
    friction = 0.99

    run = True
    while run:
        clock.tick(60)
        pygame.time.delay(50)
        for event in pygame.event.get():
            if event.type == pygame.QUIT: 
                run = False

        keys = pygame.key.get_pressed()
        dx = keys[pygame.K_RIGHT] - keys[pygame.K_LEFT]
        dy = keys[pygame.K_DOWN] - keys[pygame.K_UP]
        
        speed[0] = speed[0] * friction + accel[0] * dx
        speed[1] = speed[1] * friction + accel[1] * dy
        speed[0] = max(-max_speed, min(max_speed, speed[0]))
        speed[1] = max(-max_speed, min(max_speed, speed[1]))

        ball_pos[0] += speed[0]
        ball_pos[1] += speed[1]
        ball_rect.center = round(ball_pos[0]), round(ball_pos[1])
        
        border_rect = screen.get_rect()
        if not border_rect.contains(ball_rect):
            if ball_rect.left < 0 or ball_rect.right > width:
                speed[0] = -speed[0]
            if ball_rect.top < 0 or ball_rect.bottom > height:
                speed[1] = -speed[1]
            border_rect.clamp_ip(border_rect)
            ball_pos = list(ball_rect.center)

        screen.blit(image, (0, 0))
        screen.blit(ball, ball_rect)
        pygame.display.flip()
Minimal example:



import pygame, sys
pygame.init()

def main():
    clock = pygame.time.Clock()
    screen = pygame.display.set_mode((400, 400))
    image = pygame.Surface(screen.get_size())
    surf_center = screen.get_rect().center
    ball = pygame.Surface((30, 30), pygame.SRCALPHA)
    pygame.draw.circle(ball, "white", (15, 15), 15)
    
    ball_rect = ball.get_rect(center = surf_center)
    ball_pos = list(ball_rect.center)
    speed = [0, 0]
    accel = [0.5, 0.5]
    max_speed = 20
    friction = 0.99

    run = True
    while run:
        clock.tick(60)
        pygame.time.delay(50)
        for event in pygame.event.get():
            if event.type == pygame.QUIT: 
                run = False
            if event == pygame.KEYDOWN  and event.key == pygame.K_ESCAPE:
                run = False

        keys = pygame.key.get_pressed()
        dx = keys[pygame.K_RIGHT] - keys[pygame.K_LEFT]
        dy = keys[pygame.K_DOWN] - keys[pygame.K_UP]
        
        speed[0] = speed[0] * friction + accel[0] * dx
        speed[1] = speed[1] * friction + accel[1] * dy
        speed[0] = max(-max_speed, min(max_speed, speed[0]))
        speed[1] = max(-max_speed, min(max_speed, speed[1]))

        ball_pos[0] += speed[0]
        ball_pos[1] += speed[1]
        ball_rect.center = round(ball_pos[0]), round(ball_pos[1])
        
        border_rect = screen.get_rect().inflate(-50, -50)
        if not border_rect.contains(ball_rect):
            if ball_rect.left < border_rect.left or ball_rect.right > border_rect.right:
                speed[0] = -speed[0]
            if ball_rect.top < border_rect.top or ball_rect.bottom > border_rect.bottom:
                speed[1] = -speed[1]
            border_rect.clamp_ip(border_rect)
            ball_pos = list(ball_rect.center)

        screen.blit(image, (0, 0))
        pygame.draw.rect(screen, "red", border_rect, 3)
        screen.blit(ball, ball_rect)
        pygame.display.flip()

if __name__ == '__main__':
    main()
    pygame.quit()
    sys.exit()