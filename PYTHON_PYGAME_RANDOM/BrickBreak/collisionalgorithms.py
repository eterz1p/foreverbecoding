import pygame

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400

FPS = 144

class Brick:
    def __init__(self):

        self.surf = pygame.surface.Surface((120, 20))
        self.surf.fill('red')
        self.rect = self.surf.get_rect(center = (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2))

    def draw(self, window):
        pygame.draw.rect(window, 'red', self.rect)


class MoveRect:
    def __init__(self):

        self.color = 'white'
        self.surf = pygame.surface.Surface((20, 20))
        self.surf.fill(self.color)
        self.rect = self.surf.get_rect(center = (50, 50))

        self.collision = True

    def move(self, mouse_pos):
        self.rect.center = mouse_pos

    def collision_changer(self):
        self.collision = not self.collision

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def collide(self, brick):
        if self.rect.colliderect(brick.rect) and self.collision:
            self.detect_collision(brick)

    def coll_side(self, brick):
        wy = (self.rect.width + brick.rect.width) * (self.rect.centery - brick.rect.centery)
        hx = (self.rect.height + brick.rect.height) * (self.rect.centerx - brick.rect.centerx)

        if (wy > hx):
            if (wy > -hx):
                print('top')
            else:
                print('right')
            self.collision = False
        else:
            if (wy > -hx):
                print('left')
            else:
                print('bottom')
            self.collision = False

    def moje(self, brick):
        if self.rect.bottom >= brick.rect.top and brick.rect.top < self.rect.bottom:
            print('top')
        elif self.rect.right >= brick.rect.left and brick.rect.left < self.rect.right:
            print('left')
        elif self.rect.left <= brick.rect.right and brick.rect.right > self.rect.left:
            print('right')
        elif self.rect.top <= brick.rect.bottom and brick.rect.bottom > self.rect.top:
            print('bottom')


    def detect_collision(self, brick):
            # Calculate overlap distances
            left_overlap = abs(self.rect.right - brick.rect.left)
            right_overlap = abs(self.rect.left - brick.rect.right)
            top_overlap = abs(self.rect.bottom - brick.rect.top)
            bottom_overlap = abs(self.rect.top - brick.rect.bottom)
            
            print(left_overlap, top_overlap, right_overlap, bottom_overlap)
            
            # Find the smallest overlap - that's our collision side
            min_overlap = min(left_overlap, right_overlap, top_overlap, bottom_overlap)
            
            if min_overlap == top_overlap:
                print('top')
            elif min_overlap == bottom_overlap:
                print('bottom')
            elif min_overlap == left_overlap:
                print('left')
            elif min_overlap == right_overlap:
                print('right')

    # def coll_side(self, brick):
    #     wy = (self.rect.width + brick.rect.width) * (self.rect.centery - brick.rect.centery) 
    #     hx = (self.rect.height + brick.rect.height) * (self.rect.centerx - brick.rect.centerx)

    #     if (wy > hx):
    #         if (wy > -hx):
    #             print('top')
    #         else:
    #             print('left')
    #         self.collision = False
    #     else:
    #         if (wy > -hx):
    #             print('right')
    #         else:
    #             print('bottom')
    #         self.collision = False

            

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

    def run(self):
        brick = Brick()
        mover = MoveRect()
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    mover.collision_changer()

            mover.move(mouse_pos)
            mover.collide(brick)

            self.window.fill('grey18')


            brick.draw(self.window)
            mover.draw(self.window)

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()

def create_fleet():
    """Creates a fleet"""
    alien = Alien(self)
    alien_width, alien_height = alien.rect.size

    current_x, current_y = alien_width, alien_height
    while current_y < (self.settings.screen_height - 3 * alien_height):
        while current_x < (self.settings.screen_width - 2 * alien_width):
            self._create_alien(current_x, current_y)
            current_x += 2 * alien_width

        # Finished a row: reset x value, increment y value.
        current_x = alien_width
        current_y += 2 * alien_height

        
