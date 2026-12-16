import pygame
from random import randint, uniform

WINDOW_WIDTH = 600 * 2
WINDOW_HEIGHT = 400 * 2

FPS = 144

class Object:
    pass



class Car:
    def __init__(self):

        self.pos = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        self.vel = pygame.math.Vector2()
        self.acc = pygame.math.Vector2()

        self.color = 'orange'
        self.top_speed = 1
        self.width = 30
        self.height = 50

    def update(self):
        self.vel += self.acc
        self.pos += self.vel
        self.limit(self.top_speed)
        self._check_collisions()

    def limit(self, limit_factor):
        if self.vel.magnitude() >= limit_factor:
            self.vel = self.vel.normalize()
            self.vel *= limit_factor

    def steer(self, direction):
        if direction:
            self.acc.y -= 0.0001
        else:
            self.acc.y += 0.0001

    def draw(self, window):
        pygame.draw.rect(window, self.color, (self.pos.x, self.pos.y, self.width, self.height))

    def _check_collisions(self):
        if self.pos.y + self.height <= 0:
            self.pos.y = WINDOW_HEIGHT

        elif self.pos.y >= WINDOW_HEIGHT:
            self.pos.y = 0 - self.height

class Mover:
    def __init__(self):

        self.pos = pygame.math.Vector2(randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT))
        self.vel = pygame.math.Vector2(0, 0)
        self.acc = pygame.math.Vector2((uniform(-1, 1)), uniform((-1,1)))
        self.top_speed = 20
        self.radius = 30

    def draw(self, window):
        pygame.draw.circle(window, 'orange', self.pos, self.radius)

    def update(self):
        self.vel += self.acc
        self.pos += self.vel
        self.limit(self.top_speed)
        self._check_edges()

    def limit(self, limit_factor):
        if self.vel.magnitude() >= limit_factor:
            self.vel = self.vel.normalize()
            self.vel *= limit_factor
            
    def _check_edges(self):
        if self.pos.x - self.radius >= WINDOW_WIDTH:
            self.pos.x = 0 - self.radius

        if self.pos.x + self.radius <= 0:
            self.pos.x = WINDOW_WIDTH + self.radius
            
        if self.pos.y - self.radius >= WINDOW_HEIGHT:
            self.pos.y = 0 - self.radius

        if self.pos.y + self.radius <= 0:
            self.pos.y = WINDOW_HEIGHT + self.radius

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()


    def add_object(self):
        pass

    def run(self):

        car = Car()

        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
           
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    print(event)


            
            keys = pygame.key.get_pressed()
            if keys[pygame.K_w]:
                car.steer(direction=True)
            elif keys[pygame.K_s]:
                car.steer(direction=False)
                  

            car.update()

            self.window.fill('grey18')
            car.draw(self.window)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()


