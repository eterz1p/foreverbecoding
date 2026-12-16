import pygame

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400

FPS = 144

class Racket:
    def __init__(self, pos, lenght, height, color):

        self.pos = pos
        self.lenght = lenght
        self.height = height
        self.color = color
        self.rect = pygame.Rect(self.pos[0], self.pos[1], self.lenght, self.height)
        self.rect.center = 50, 50

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def move(self, mouse_pos):
        pass
        

class Ball:
    def __init__(self, x, y, radius, color):

        self.radius = radius
        self.color = color
        self.position = pygame.math.Vector2(x, y)
        self.velocity = pygame.math.Vector2(10, -10)
        self.bounce = 0
        self.speed = 5
        self.reduction = 0.1

    def draw(self, window):
        pygame.draw.circle(window, self.color, self.position, self.radius)
        
    def move(self, dt):
        self.position.y += self.velocity.y * self.speed * dt
        self.position.x += self.velocity.x * self.speed * dt

        if self.position.y >= WINDOW_HEIGHT - self.radius:
            self.speed *= (1 + self.reduction + self.bounce)
            self.bounce += 0.01
            self.position.y = WINDOW_HEIGHT - self.radius
            self.velocity.y *= -1

        if self.position.y <= 0 + self.radius:
            self.speed *= (1 + self.reduction + self.bounce)
            self.bounce += 0.01
            self.position.y = 0 + self.radius
            self.velocity.y *= -1

        if self.position.x >= WINDOW_WIDTH - self.radius:
            self.speed *= (1 + self.reduction + self.bounce)
            self.bounce += 0.01
            self.position.x = WINDOW_WIDTH - self.radius
            self.velocity.x *= -1

        if self.position.x <= 0 + self.radius:
            self.speed *= (1 + self.reduction + self.bounce)
            self.bounce += 0.01
            self.position.x = 0 + self.radius
            self.velocity.x *= -1

        self.speed = min(self.speed, 500)


class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()


    def run(self):
        racket = Racket((50, 50), 50, 50, 'red')
        ball = Ball(50, 50, 10, 'white')
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False

            # updates
            ball.move(dt)

            self.window.fill('grey18')
            ball.draw(self.window)
            racket.draw(self.window)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
