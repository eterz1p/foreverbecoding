import pygame
from copy import deepcopy
from settings import *
from inputhandler import InputHandler
from paddle import Paddle
from ball import Ball
from brick import BrickLayer

class Game:
    def __init__(self):

        self.pygame_init()
        self.input_handler = InputHandler(self)
        self.brick_layer = BrickLayer()

        self.Paddle = Paddle(PADDLE_WIDTH, PADDLE_HEIGHT, PADDLE_COLOR)
        self.Balls = [Ball(BALL_SIZE, BALL_COLOR)]

        self.Bricks = self.brick_layer.lay_bricks(start_x=50, start_y=50)
        # print(self.Bricks[0].rect.left, self.Bricks[-1].rect.right)

    def pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption(CAPTION)
        self.clock = pygame.time.Clock()

    def reset(self):
        self.Paddle.reset()
        for ball in self.Balls:
            ball.reset(self.Paddle)
        self.Bricks = deepcopy(self.brick_layer.reset())

    def run(self):
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            keys = pygame.key.get_pressed()

            running = self.input_handler.handle_input()

            # UPDATE
            self.Paddle.update(self.Balls, keys)
            
            for ball in self.Balls:
                ball.update(self.Paddle, self.Bricks)

            self.Bricks = self.brick_layer.update_brick_status(self.Bricks)

            # DRAW
            self.window.fill(BACKGROUND_COLOR)

            self.Paddle.draw(self.window)
            
            for brick in self.Bricks:
                brick.draw(self.window)

            for ball in self.Balls:
                ball.draw(self.window)
                
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()
        
