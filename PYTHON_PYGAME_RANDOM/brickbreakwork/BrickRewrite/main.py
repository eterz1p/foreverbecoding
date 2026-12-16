import pygame
from paddlenew import Paddle
from ballnew import Ball
from inputhandler import InputHandler
from objectspawner import ObjectSpawner
from settings import *
vec = pygame.math.Vector2

class Game:
    def __init__(self):

        self._init_pygame()
        self.input_handler = InputHandler(self)
        
        self.Paddle = Paddle(
            size=(DEFAULT_PADDLE_WIDTH, DEFAULT_PADDLE_HEIGHT),
            color=PADDLE_COLOR, 
            position=(WINDOW_WIDTH // 2, WINDOW_HEIGHT - PADDLE_BOTTOM_PADDING))
        
        self.Ball = Ball(
            size=(DEFAULT_BALL_SIZE, DEFAULT_BALL_SIZE),
            color=BALL_COLOR,
            position=(0, 0))
        self.Ball.set_caught_state(is_caught=True) # Set initial ball as caught
        
        self.Balls = [self.Ball]
        self.Bricks = []

        self.object_spawner = ObjectSpawner(self.Balls, self.Bricks)
        self.object_spawner.add_object(Ball, 'ball') # Add object to spawner handler

    def _init_pygame(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption(CAPTION)
        self.clock = pygame.time.Clock()

    def run(self):
        running = True
        while running:
            
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            keys = pygame.key.get_pressed()

            running = self.input_handler.handle_input(mouse_pos)

            # UPDATE
            self.Paddle.update(keys, self.Balls)
            for ball in self.Balls:
                ball.update(self.Paddle)  

            # DRAW
            self.window.fill(BACKGROUND_COLOR)

            for ball in self.Balls:
                ball.draw(self.window)
            self.Paddle.draw(self.window)
                    

            self.object_spawner.draw_spawn_vector(self.window, mouse_pos)
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()