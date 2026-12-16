import pygame
vec = pygame.math.Vector2

WINDOW_WIDTH = 1200
WINDOW_HEIGHT = 800 

FPS = 144

class Object:
    def __init__(self, size, color, position=(0, 0)):

        self.size = size
        self.color = color
        self.surf = self._create_surf()

        self.rect = self.surf.get_frect()
        self.old_rect = self.rect.copy()

        self.position = vec(position)
        self.acceleration = vec()
        self.velocity = vec()

    def _create_surf(self):
        surf = pygame.surface.Surface((self.size[0], self.size[1]))
        surf.fill(self.color)
        return surf
    
    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)
    
    def update_rect(self):
        self.rect.center = self.position

    def update_old_rect(self):
        self.old_rect = self.rect.copy()

class Obstacle(Object):
    def __init__(self, size, color, position):
        super().__init__(size, color, position)

    def update(self):
        self.update_old_rect()
        self.update_rect()

    def throw(self, new_velocity: pygame.math.Vector2):
        
        self.velocity = new_velocity


class Player(Object):
    def __init__(self, size, color, position=(0, 0)):
        super().__init__(size, color, position)

        self.max_speed = 3
        self.speed = 0.2

    def collided_obstacles(self, obstacles):
        return [obstacle for obstacle in obstacles if self.rect.colliderect(obstacle.rect)]

    def collisions(self, obstacles):

        for obstacle in self.collided_obstacles(obstacles):

            if self.rect.bottom >= obstacle.rect.top and self.old_rect.bottom <= obstacle.old_rect.top:
                print("top")
                self.position.y  = (obstacle.rect.top - self.size[0] // 2) - 1

            elif self.rect.top <= obstacle.rect.bottom and self.old_rect.top >= obstacle.old_rect.bottom:
                print("bottom")
                self.position.y  = (obstacle.rect.bottom + self.size[0] // 2) + 1

            elif self.rect.left <= obstacle.rect.right and self.old_rect.left >= obstacle.old_rect.right:
                print("left")
                self.position.x  = (obstacle.rect.right + self.size[0] // 2) + 1

            elif self.rect.right >= obstacle.rect.left and self.old_rect.right <= obstacle.old_rect.left:
                print("right")
                self.position.x  = (obstacle.rect.left - self.size[0] // 2) - 1

            self.update_rect()

    def update(self, keys):
        self.acceleration *= 0

        if keys[pygame.K_d]:
            self.acceleration.x += self.speed

        if keys[pygame.K_a]:
            self.acceleration.x += -self.speed

        if keys[pygame.K_w]:
            self.acceleration.y += -self.speed

        if keys[pygame.K_s]:
            self.acceleration.y += self.speed

        
        self.velocity += self.acceleration

        if self.velocity.length() > 0:
            direction = self.velocity.normalize()  # Get unit vector
            self.velocity = direction * min(self.velocity.length(), self.max_speed)
            if abs(self.velocity.length()) < 0.15:
                self.velocity *= 0 

        
        self.velocity *= 0.95 

        self.update_old_rect()
        print(self.velocity)
        self.position += self.velocity

        # limit movement to edges and handle bounces
        if self.position.x + self.size[0] // 2 >= WINDOW_WIDTH:
            self.position.x = WINDOW_WIDTH - self.size[0] // 2
            self.velocity.x *= -0.85 # Bounces of edge

        elif self.position.x - self.size[0] // 2 <= 0:
            self.position.x = 0 + self.size[0] // 2
            self.velocity.x *= -0.85 # Bounces of edge

        self.update_rect()



class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def run(self):
        obstacles = [Obstacle((100, 100), 'red', (100, 100)), Obstacle((100, 100), 'red', (205, 180))]
        player = Player((40, 40), 'orange', (500, 700))
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            keys = pygame.key.get_pressed()

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.MOUSEBUTTONDOWN:
                    box = Obstacle((100, 100), 'red', mouse_pos)
                    obstacles.append(box)


            for obstacle in obstacles:
                obstacle.update()

            player.update(keys)
            player.collisions(obstacles)

            self.window.fill('grey18')
            player.draw(self.window)

            for obstacle in obstacles:
                obstacle.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
