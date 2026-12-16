import pygame as pg
import math
import random

class Triangle(pg.sprite.Sprite):
    def __init__(self, groups):
        super().__init__(groups)
        self.image = pg.Surface((50,50))
        self.image.fill("lightskyblue4")
        pg.draw.polygon(self.image, 'darkorange', ((25,0), (0,50), (50,50)))
        self.rect = self.image.get_frect(center = (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2))
        self.rect = self.rect.inflate(-20, -20)
        self.health = 100
        self.first_shot = False
        self.machine_spm = 50
        self.weapons = ['pistol', 'machinegun']
        self.pistol_mag_size = 10
        self.machine_mag_size = 50
        self.weapon_mags = {'pistol': self.pistol_mag_size, 'machinegun': self.machine_mag_size}
        self.picked_weapon = 'pistol'
        self.machine_delay = pg.event.custom_type()
        self.shot_fired = False
        pg.time.set_timer(self.machine_delay, self.machine_spm)

    def mouse_angle(self):
        difference_x = pg.mouse.get_pos()[0] - self.rect.centerx
        difference_y = pg.mouse.get_pos()[1] - self.rect.centery
        angle_radians = math.atan2(-difference_y, difference_x)
        angle_degrees = math.degrees(angle_radians)
        #pg.draw.line(display_surface, "RED", self.rect.center, pg.mouse.get_pos()) # LASER ACTION
        angle_degrees = angle_degrees if angle_degrees >= 0 else 360 + angle_degrees
        return angle_degrees

    def update(self, dt):
        angle_degrees = self.mouse_angle() - 90
        old_center = self.rect.center
        rotated_surf = pg.transform.rotate(self.image, (angle_degrees))
        rect = rotated_surf.get_frect()
        rect.center = old_center
        display_surface.blit(rotated_surf, rect.topleft)

    def fire_bullet(self):
        mouse_keys = pg.mouse.get_just_pressed()
        mouse_keys = mouse_keys if self.picked_weapon == 'pistol' else pg.mouse.get_pressed()
        if mouse_keys[0] and self.picked_weapon == 'pistol' and self.weapon_mags['pistol'] >= 1:
            x, y = pg.mouse.get_pos()
            Bullet(self, x, y, (all_sprites, bullet_sprites))
            self.weapon_mags['pistol'] = self.weapon_mags['pistol'] - 1
            self.shot_fired = True
            
    def change_weapon(self, event):
        current_index = self.weapons.index(self.picked_weapon)
        next_index = (current_index + 1 if event == -1 else current_index - 1) % len(self.weapons)
        self.picked_weapon = self.weapons[next_index]
        print(self.picked_weapon)

    def reload_weapon(self):
        keys = pg.key.get_just_pressed()
        if keys[pg.K_r]:
            key = self.picked_weapon
            if key == 'pistol':
                self.weapon_mags[key] = self.pistol_mag_size
            elif key == 'machinegun':
                self.weapon_mags[key] = self.machine_mag_size
                    
class HealthBar:
    def __init__(self, triangle):
        self.triangle = triangle
        self.image = pg.Surface((self.triangle.health,10))
        self.image.fill("lightskyblue4")
        pg.draw.rect(self.image, "crimson", (0,0,self.triangle.health,10), 0, 10)
        self.rect = self.image.get_frect()
        self.rect.centerx = self.triangle.rect.centerx
        self.rect.centery = self.triangle.rect.centery + 50

    def update_health(self):
        self.image = pg.Surface((self.triangle.health,10))
        self.image.fill("lightskyblue4")
        pg.draw.rect(self.image, "crimson", (0,0,self.triangle.health,10), 0, 10)
        if self.triangle.health <= 0:
            self.triangle.health = 100 # TYMCZASEM
            print("DEAD")
        
    def show_health_bar(self):
        display_surface.blit(self.image, self.rect)

class AmmoBar:
    def __init__(self, triangle):
        self.triangle = triangle
        self.width = 20
        self.height = 70
        self.image = pg.Surface((self.width, self.height))
        self.image.fill('black')
        self.rect = self.image.get_frect()
        self.ammo_spacing = 0
        self.count = 0 

    def show_ammo_in_bar(self):
        AMMO_SPACING = 7
        AMMO_UNIT_HEIGHT = 5
        
        if self.triangle.picked_weapon == 'pistol':
            mag_size = self.triangle.weapon_mags['pistol']
            mag_bar_height = self.triangle.pistol_mag_size
            self.triangle.shot_fired = True
        elif self.triangle.picked_weapon == 'machinegun':
            mag_size = self.triangle.weapon_mags['machinegun']
            mag_bar_height = self.triangle.machine_mag_size
            self.triangle.shot_fired = True

        if self.triangle.shot_fired:
            self.count = 0
            self.ammo_spacing = 0
            self.image = pg.Surface((self.width, (AMMO_SPACING * mag_bar_height)))
            self.image.fill('black')
            self.triangle.shot_fired = False

        for i in range(mag_size):
            if self.count >= mag_size:
                break
            pg.draw.rect(
                self.image,
                    'red',
                (0, self.ammo_spacing, self.width, AMMO_UNIT_HEIGHT)
            )
            self.ammo_spacing += AMMO_SPACING
            self.count += 1

    def show_ammo_bar(self):
        display_surface.blit(self.image, self.rect)

class Enemy(pg.sprite.Sprite):
    def __init__(self, triangle, groups):
        super().__init__(groups)
        self.triangle = triangle
        self.image = pg.Surface((30,30))
        self.image.fill("lightskyblue4")
        pg.draw.rect(self.image, "firebrick", (0,0,30,30), 0, 25)
        self.rect = self.image.get_frect()

        self.spawn_positions = {
            'n': lambda: (random.randint(0, WINDOW_WIDTH), -100),
            's': lambda: (random.randint(0, WINDOW_WIDTH), (WINDOW_HEIGHT + 100)),
            'w': lambda: (-100, random.randint(0, WINDOW_HEIGHT)),
            'e': lambda: (WINDOW_WIDTH + 100, random.randint(0, WINDOW_HEIGHT))
        }
        self.attack_direction = [random.choice(['n', 's', 'w', 'e'])]
        self.rect.center = self.spawn_positions[self.attack_direction[0]]()
   
        self.speed = 150
        self.damage = 10

        self.direction = pg.math.Vector2(
            self.triangle.rect.centerx - self.rect.centerx,
            self.triangle.rect.centery - self.rect.centery)
        
        if self.direction.length() > 0:
            self.direction = self.direction.normalize()


    def update(self, dt):
        self.rect.center += self.direction * self.speed * dt
        display_surface.blit(self.image, self.rect)
        if self.rect.colliderect(self.triangle.rect):
            self.kill()
            self.triangle.health -= self.damage
         
class Bullet(pg.sprite.Sprite):
    def __init__(self, triangle, x, y, groups):
        super().__init__(groups)

        self.triangle = triangle

        self.surface = pg.Surface((5,5))
        self.surface.fill("darkorange")
        self.rect = self.surface.get_frect()
        self.rect.center = self.triangle.rect.center
        self.creation_time = pg.time.get_ticks()
        self.x = x #
        self.y =y #
        self.live_time = 5000
        self.speed = 300

        if self.triangle.picked_weapon == 'machinegun':
            self.spread(-50,50) 
        if self.triangle.picked_weapon == 'pistol':
            self.spread(-10,10) 
        
        self.direction = pg.math.Vector2(
            self.x - self.rect.centerx,
            self.y - self.rect.centery)
        
        if self.direction.length() > 0:
            self.direction = self.direction.normalize()

        if not self.direction[0] and not self.direction[1]: # to po to zeby 0,0 bullet nie stal w miejscu
            self.direction[0] = 1

    def spread(self, a, b):
        self.x, self.y = self.x + random.randint(a,b), self.y + random.randint(a,b)

    def update(self, dt):
        self.rect.center += self.direction * self.speed * dt
        display_surface.blit(self.surface, self.rect)
        if pg.time.get_ticks() - self.creation_time >= self.live_time:
            self.kill()
        if pg.time.get_ticks() - self.creation_time >= 100:
            self.surface.fill("black")

def machinegun_shooting():
    x_mouse, y_mouse = pg.mouse.get_pos()
    if not triangle.first_shot and triangle.weapon_mags['machinegun'] >= 1:
        Bullet(triangle, x_mouse, y_mouse, (all_sprites, bullet_sprites))
        triangle.weapon_mags['machinegun'] = triangle.weapon_mags['machinegun'] - 1
        triangle.first_shot = True
        triangle.shot_fired = True
    elif triangle.first_shot and event.type == triangle.machine_delay and triangle.weapon_mags['machinegun'] >= 1:
        Bullet(triangle, x_mouse, y_mouse, (all_sprites, bullet_sprites))
        triangle.weapon_mags['machinegun'] = triangle.weapon_mags['machinegun'] - 1
        triangle.shot_fired = True

# general setup
pg.init()
WINDOW_WIDTH, WINDOW_HEIGHT = 1280, 720
display_surface = pg.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
pg.display.set_caption("Triangle")
running = True
clock = pg.time.Clock()

# objects
all_sprites = pg.sprite.Group()
bullet_sprites = pg.sprite.Group()
enemy_sprites = pg.sprite.Group()
triangle = Triangle(all_sprites)
health = HealthBar(triangle)
ammo = AmmoBar(triangle)

# events
enemy_spawn = pg.event.custom_type()
pg.time.set_timer(enemy_spawn, 500) #spawn rate value

while running:
    dt = clock.tick() / 1000
    # event loop
    for event in pg.event.get():
        if event.type == pg.QUIT:
            running = False
        if event.type == enemy_spawn:
            enemy = Enemy(triangle, (all_sprites, enemy_sprites))
        if event.type == pg.MOUSEWHEEL:
               triangle.change_weapon(event.y)
        if pg.mouse.get_pressed()[0] and triangle.picked_weapon == 'machinegun':
            machinegun_shooting()
        if not pg.mouse.get_pressed()[0]:
            triangle.first_shot = False

    for bullet in bullet_sprites:
        hit = pg.sprite.spritecollide(bullet, enemy_sprites, True)

    triangle.fire_bullet()
    triangle.reload_weapon()
    health.update_health()

    # draw the game
    display_surface.fill('lightskyblue4')
    all_sprites.update(dt)
    ammo.show_ammo_bar()
    ammo.show_ammo_in_bar()
    health.show_health_bar()


    pg.display.update()

pg.quit()