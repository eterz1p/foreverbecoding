import pygame
from os.path import join
from random import randint, uniform
import math

class Player(pygame.sprite.Sprite):
    def __init__(self, groups):
        super().__init__(groups)
        self.image = pygame.image.load(join('images', 'player.png')).convert_alpha()
        self.rect = self.image.get_frect(center = (WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2))

        self.direction = pygame.math.Vector2()
        self.speed = 300

        # cooldown
        self.can_shoot = True
        self.laser_shoot_time = 0
        self.cooldown_duration = 400

        # mask
        self.mask = pygame.mask.from_surface(self.image)
        # mask_surf = mask.to_surface()
        # mask_surf.set_colorkey((0,0,0))
        # self.image = mask_surf

    def laser_timer(self):
        if not self.can_shoot:
            current_time = pygame.time.get_ticks()
            if current_time - self.laser_shoot_time >= self.cooldown_duration:
                self.can_shoot = True
            
    def update(self, dt):
        keys = pygame.key.get_pressed()
        self.direction.x = int(keys[pygame.K_d]) - int(keys[pygame.K_a])
        self.direction.y = int(keys[pygame.K_s]) - int(keys[pygame.K_w])
        if self.direction[0] and self.direction[1]:
            normalized = math.sqrt(self.direction[0] ** 2 + self.direction[1] ** 2)
            self.direction.x = self.direction[0] / normalized
            self.direction.y = self.direction[1] / normalized
        self.rect.center += self.direction * self.speed * dt
        self.laser_timer()

    def rotate(self):
        """TESTOWE"""
        dx = pygame.mouse.get_pos()[0] - self.rect.centerx
        dy = -(pygame.mouse.get_pos()[1] - self.rect.centery)
        angle = math.degrees(math.atan2(dy, dx)) - 90
        self.image = pygame.transform.rotate(self.image, angle)
        self.rect = self.image.get_frect()


    def ship_fire(self):
        recent_keys = pygame.key.get_just_pressed()
        if recent_keys[pygame.K_SPACE] and self.can_shoot:
            Laser(laser_surf, self.rect.midtop, (all_sprites, laser_sprites))
            self.can_shoot = False
            self.laser_shoot_time = pygame.time.get_ticks()

class Star(pygame.sprite.Sprite):
    def __init__(self, groups, star_surf):
        super().__init__(groups)
        self.image = star_surf
        self.rect = self.image.get_frect(center = (randint(0, WINDOW_WIDTH), randint(0, WINDOW_HEIGHT)))

class Laser(pygame.sprite.Sprite):
    def __init__(self, surf, pos, groups):
        super().__init__(groups)
        self.image = surf
        self.rect = self.image.get_frect(midbottom = pos)
        self.speed = 400

    def update(self, dt):
        self.rect.centery -= self.speed * dt
        if self.rect.bottom <= 0:
            self.kill()

class Meteor(pygame.sprite.Sprite):
    def __init__(self, surf, pos, groups):
        super().__init__(groups)
        self.original_surf = surf
        self.image = self.original_surf
        self.rect = self.image.get_frect(center = pos)
        self.speed = randint(400, 500)
        self.creation_tick = pygame.time.get_ticks()
        self.lifetime = 5000
        self.direction = pygame.math.Vector2(uniform(-0.5, 0.5), 1)
        self.direction = self.direction.normalize()

        self.rotation = 0
        self.rot_speed = randint(-50,50)

    def update(self, dt):
        self.rect.center += self.direction * self.speed * dt
        if pygame.time.get_ticks() - self.creation_tick >= self.lifetime:
            self.kill()

        self.rotation += self.rot_speed * dt
        self.image = pygame.transform.rotozoom(self.original_surf, self.rotation, 1)
        self.rect = self.image.get_frect(center = self.rect.center)
        
class Explosion(pygame.sprite.Sprite):
    def __init__(self, x, y, sprites, groups):
        super().__init__(groups)
        self.sprites_dict = sprites
        self.current_sprite = 0
        self.image = self.sprites_dict[self.current_sprite]
        self.rect = self.image.get_frect()
        self.rect.midtop = x, y
        self.current_sprite = 0
        self.animation = True

    def update(self, dt):
        if self.animation:
            self.current_sprite += 50 * dt
            self.image = self.sprites_dict[int(self.current_sprite) % len(self.sprites_dict)]
            if self.current_sprite >= len(self.sprites_dict) - 1:
                self.current_sprite = 0
                self.animation = False
                self.kill()

class Score(pygame.sprite.Sprite):
    def __init__(self, surf):
        self.imported = surf
        self.points = 0

    def render(self):
        score_surf = self.imported.render(str(self.points), True, "azure3")
        w, h = score_surf.get_size()
        rect = score_surf.get_frect()
        rect.center = (WINDOW_WIDTH / 2, WINDOW_HEIGHT - 50)
        rect_outline = pygame.Rect(0,0,(w+20),h)
        rect_outline.center = (WINDOW_WIDTH / 2, WINDOW_HEIGHT - 56)
        pygame.draw.rect(display_surface, "azure3", rect_outline, 5, 10)
        display_surface.blit(score_surf, rect)

    def add_points(self, value = 1):
        self.points += value
        
def collisions():
    collision_sprites = pygame.sprite.spritecollide(player, meteor_sprites, True, pygame.sprite.collide_mask)
    if collision_sprites:
        font_class.points = 0
    for laser in laser_sprites:
        laser_collision = pygame.sprite.spritecollide(laser, meteor_sprites, True)
        if laser_collision:
            x, y = laser.rect.midtop
            Explosion(x, y, explosions, all_sprites)
            font_class.add_points(value = 100)
            laser.kill()


# general setup
pygame.init()
WINDOW_WIDTH, WINDOW_HEIGHT = 1280, 720
display_surface = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
pygame.display.set_caption("Space Shooter")
running = True
clock = pygame.time.Clock()


# imports 
star_surf = pygame.image.load(join('images', 'star.png')).convert_alpha()
meteor_surf = pygame.image.load(join('images', 'meteor.png')).convert_alpha()
laser_surf = pygame.image.load(join('images', 'laser.png')).convert_alpha()
font_import = pygame.font.Font(join('images', 'Oxanium-Bold.ttf'), 40)
explosions = {}
for number, explosion in enumerate(range(21)):
    explosion = pygame.image.load(join('images', 'explosion', f'{explosion}.png')).convert_alpha()
    explosions[number] = explosion

# sprites
all_sprites = pygame.sprite.Group()
meteor_sprites = pygame.sprite.Group()
laser_sprites = pygame.sprite.Group()
for i in range(20):
    Star(all_sprites, star_surf)
player = Player(all_sprites)
font_class = Score(font_import)

# custom events
meteor_event = pygame.event.custom_type()
pygame.time.set_timer(meteor_event, 400)

point_up = pygame.event.custom_type()
pygame.time.set_timer(point_up, 100)


while running:
    dt = clock.tick() / 1000
    # event loop
    for event in pygame.event.get():
        if event.type == pygame.QUIT:
            running = False
        if event.type == meteor_event:
            Meteor(meteor_surf, (randint(0, WINDOW_WIDTH), randint(-200,-100)), (all_sprites, meteor_sprites))
        if event.type == point_up:
            font_class.add_points()

    #Updates
    all_sprites.update(dt)
    player.ship_fire()
    collisions()


    # draw the game
    display_surface.fill('gray18')
    all_sprites.draw(display_surface)
    font_class.render()
    pygame.display.update()

pygame.quit()