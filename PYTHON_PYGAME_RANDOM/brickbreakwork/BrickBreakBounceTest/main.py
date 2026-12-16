import pygame
from settings import *
from inputhandler import InputHandler
from paddle import Paddle
from ball import Ball
vec = pygame.math.Vector2

class Game:
    def __init__(self):

        self._init_pygame()
        self.input_handler = InputHandler(self)

        self.Paddle = Paddle(PADDLE_WIDTH, PADDLE_HEIGHT, PADDLE_COLOR)
        self.Balls = [Ball(BALL_SIZE, BALL_COLOR, vec(), (0, 0))] # starting ball

        self.spawn = True
        self.ball_direction_vec = vec(0, -1)

    def _init_pygame(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption(CAPTION)
        self.clock = pygame.time.Clock()

    def draw_direction_vector(self, mouse_pos):
        if not self.spawn:
            return
        
        mouse_vec = vec(mouse_pos)
        scaled_direction_vector = self._scale_vector(self.ball_direction_vec, LINE_LENGTH)
        rotation_vector = scaled_direction_vector + mouse_vec
        pygame.draw.line(self.window, 'green', mouse_pos, rotation_vector)

    def _scale_vector(self, vector, lenght):
        """ Scale a given vector and return a copy of it """
        scaled_vector = vector.copy()
        scaled_vector.scale_to_length(lenght)
        return scaled_vector

    def rotate_ball_vel(self, increase):
        if not self.spawn:
            return
        angle = SPAWN_ANGLE_VALUE if increase else -SPAWN_ANGLE_VALUE
        self.ball_direction_vec.rotate_ip(angle)

    def spawn_ball(self, mouse_pos):
        if not self.spawn:
            return
        
        ball = Ball(BALL_SIZE, BALL_COLOR, self.ball_direction_vec.copy(), mouse_pos, spawned=True)
        self.Balls.append(ball)

    def run(self):
        running = True
        while running:
            
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            keys = pygame.key.get_pressed()

            running = self.input_handler.handle_input(mouse_pos)
            
            # Temp prints if any

            # UPDATE
            self.Paddle.update(self.Balls, keys)

            for ball in self.Balls:
                ball.update(self.Paddle)

            # DRAW
            self.window.fill(BACKGROUND_COLOR)

            for ball in self.Balls:
                ball.draw(self.window)

            self.Paddle.draw(self.window)
            self.draw_direction_vector(mouse_pos)
            
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
