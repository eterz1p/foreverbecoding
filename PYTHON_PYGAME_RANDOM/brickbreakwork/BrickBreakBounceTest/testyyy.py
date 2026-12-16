import pygame
import math
from particle import *

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400

FPS = 144

class Brick:
    def __init__(self):
        
        self.dimensions = pygame.math.Vector2(120,20)
        self.surf = pygame.surface.Surface(self.dimensions)
        self.position = pygame.math.Vector2(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        self.rect = self.surf.get_rect(center = self.position)
        self.color = 'red'

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)


class Ball:
    def __init__(self):

        self.size = 20
        self.surf = pygame.surface.Surface((20, 20))
        self.position = vec()
        self.rect = self.surf.get_rect()
        self.color = 'white'

    def draw(self, window):
        pygame.draw.rect(window, self.color, self.rect)

    def update_pos(self, pos, obstacle):
        normals = {
            "top": vec(0, -1),
            "bottom": vec(0, 1),
            "left": vec(-1, 0),
            "right": vec(1, 0)
        }
        self.position = pos
        self.rect.center = self.position
        if self.rect.colliderect(obstacle.rect):
            xd = self.vector_collision_all_sides(obstacle)
            obstacle_to_ball = self.position - obstacle.position
            obstacle_to_ball.normalize_ip()
            cos_theta = obstacle_to_ball.dot(normals[xd])
            print(cos_theta, obstacle_to_ball)

    # def vector_collision_all_sides(self, obstacle):
    #     normals = {
    #         "top": vec(0, -1),
    #         "bottom": vec(0, 1),
    #         "left": vec(-1, 0),
    #         "right": vec(1, 0)
    #     }

    #     best_alignment = -2  # Start below the minimum possible dot product (-1)
    #     collision_side = None

    #     obstacle_to_ball = self.position - obstacle.position
    #     if obstacle_to_ball.length() > 0:
    #         obstacle_to_ball = obstacle_to_ball.normalize()

    #     for side, normal in normals.items():
    #         alignment = obstacle_to_ball.dot(normal)
    #         if alignment > best_alignment:
    #             best_alignment = alignment
    #             collision_side = side

    #     return collision_side
    

    def vector_collision_all_sides(self, obstacle):
        # Vector from obstacle to ball
        delta = self.position - obstacle.position
        
        # Calculate overlap on each axis
        x_overlap = (self.rect.width + obstacle.rect.width)/2 - abs(delta.x)
        y_overlap = (self.rect.height + obstacle.rect.height)/2 - abs(delta.y)
        
        # If x_overlap is smaller, we have a horizontal collision
        if x_overlap < y_overlap:
            return "right" if delta.x > 0 else "left"
        # Otherwise, we have a vertical collision
        else:
            return "top" if delta.y < 0 else "bottom"


    # def vector_collision_side(self, obstacle):
    #     obstacle_up_facing_vec = vec(0, -1)
    #     ball_to_obstacle = self.position - obstacle.position
    #     if ball_to_obstacle.length() != 0:
    #         ball_to_obstacle = ball_to_obstacle.normalize()
    #     cos_theta = ball_to_obstacle.dot(obstacle_up_facing_vec)
    #     if cos_theta >= 0:
    #         print('top')
    #     else:
    #         print('bottom')
    #     # angle = math.acos(cos_theta)
    #     # print(math.degrees(angle))

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()

        self.particle_handler = ParticleHandler()

    def run(self):
        brick = Brick()
        ball = Ball()
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000

            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                if event.type == pygame.KEYDOWN:
                    self.particle_handler.create_particles(mouse_pos, 'orange')

            ball.update_pos(mouse_pos, brick)

            self.window.fill('grey18')

            brick.draw(self.window)
            ball.draw(self.window)

            self.particle_handler.draw_particles(self.window)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()


def apply_paddle_influence(ball_velocity, paddle_velocity):
    # Get the paddle's horizontal speed
    paddle_speed = abs(paddle_velocity.x)
    
    # Define maximum angle change (in degrees)
    max_angle_change = 45  # Adjust this to taste
    
    # Direction of spin based on paddle direction
    spin_direction = 1 if paddle_velocity.x > 0 else -1
    
    # Calculate angle adjustment
    angle_adjustment = paddle_speed * max_angle_change/10 * spin_direction
    
    # Apply the rotation to the ball's velocity
    return ball_velocity.rotate(angle_adjustment)


def handle_paddle_collision(self):
    if self.ball.rect.colliderect(self.paddle.rect):
        # Normal collision response (bouncing off the paddle)
        collision_side = self.ball.collision_side(self.paddle)
        side_normal = OBSTACLE_REFLECTION_NORMALS[collision_side]
        self.ball.velocity.reflect_ip(side_normal)
        
        # Apply paddle influence
        self.ball.velocity = apply_paddle_influence(self.ball.velocity, self.paddle.velocity)
        

    def raycast_collision(self, obstacle):
    # Previous position (from last frame)
        prev_pos = self.position - self.velocity
        
        # Current position
        curr_pos = self.position
        
        # Direction vector for the ray
        ray_dir = (curr_pos - prev_pos).normalize()
        ray_length = (curr_pos - prev_pos).length()
        
        # Calculate the obstacle's bounds
        min_x = obstacle.position.x - obstacle.rect.width/2
        max_x = obstacle.position.x + obstacle.rect.width/2
        min_y = obstacle.position.y - obstacle.rect.height/2
        max_y = obstacle.position.y + obstacle.rect.height/2
        
        # Calculate intersection times with each face of the obstacle
        # (assuming ray equation: pos = prev_pos + t * ray_dir)
        t_near_x = (min_x - prev_pos.x) / ray_dir.x if ray_dir.x != 0 else float('-inf')
        t_far_x = (max_x - prev_pos.x) / ray_dir.x if ray_dir.x != 0 else float('inf')
        t_near_y = (min_y - prev_pos.y) / ray_dir.y if ray_dir.y != 0 else float('-inf')
        t_far_y = (max_y - prev_pos.y) / ray_dir.y if ray_dir.y != 0 else float('inf')
        
        # Ensure near is smaller than far
        if t_near_x > t_far_x:
            t_near_x, t_far_x = t_far_x, t_near_x
        if t_near_y > t_far_y:
            t_near_y, t_far_y = t_far_y, t_near_y
        
        # Find the latest of the near values and earliest of the far values
        t_enter = max(t_near_x, t_near_y)
        t_exit = min(t_far_x, t_far_y)
        
        # If there's no intersection or intersection is beyond ray length
        if t_enter > t_exit or t_enter < 0 or t_enter > ray_length:
            return None  # No collision
        
        # Determine which face was hit first
        if t_near_x > t_near_y:
            return "left" if ray_dir.x > 0 else "right"
        else:
            return "top" if ray_dir.y > 0 else "bottom"
        
collision_handlers = {
    'top': handle_top_collision,
    'bottom': handle_bottom_collision,
    'left': handle_left_collision,
    'right': handle_right_collision
}

if collision_side in collision_handlers:
    collision_handlers[collision_side](obstacle)
