import pygame
from settings import *
from inputhandler import InputHandler
from infodisplay import InfoDisplay
from object import Ball

vec = pygame.math.Vector2
GRAVITY = (vec(0, 1) * GRAVITY_FACTOR)

class Playground:
    def __init__(self):

        self._init_pygame()
        self.input_handler = InputHandler(self)
        self.info_display = InfoDisplay(self.window.get_rect().topleft, font_size=20)

        self.Objects = []
        self.Selected_Object = None

        self.select = False
        self.spawn_object = 'ball'
        self.picked_color = 'orange'
        self.scroll_size = 50

        self.Grab_Force = vec(0, 0)

        self.update = True

    def _init_pygame(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption('2DPlayground')
        self.clock = pygame.time.Clock()
                
    def total_force(self, *forces):
        total_force = vec()
        for force in forces:
            total_force += force
        return total_force

    def object_info(self):
        if not self.Selected_Object:
            return ['None', 'None', 'None', 'None', 'None']
        else:
            return [self.Selected_Object.position,
                    self.Selected_Object.velocity,
                    self.Selected_Object.acceleration,
                    self.Selected_Object.velocity.length(),
                    self.Selected_Object.grabbed,]

    def load_object(self, mouse_pos,  radius, picked_color):
        if self.spawn_object == 'ball':
            self.Objects.append(Ball(mouse_pos, radius, picked_color))

    def update_playground(self, total_force, mouse_pos, left_mouse_pressed):
        if self.update:
            for ball in self.Objects:
                ball.update(total_force, mouse_pos, left_mouse_pressed)

    def draw_playground(self):
        for ball in self.Objects:
            ball.draw(self.window)

    def run(self):

        running = True
        while running:

            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            current_fps = int(self.clock.get_fps())

            running, left_mouse_pressed = self.input_handler.handle_input(mouse_pos)

            # return total force of all vectors
            gravity_force = GRAVITY

            # UPDATE_OBJECT
            self.update_playground(gravity_force, mouse_pos, left_mouse_pressed)

            # DRAW
            self.window.fill(BACKGROUND_COLOR)

            self.draw_playground()

            self.info_display.show(
                self.window,

                FPS=current_fps,
                SIZE=self.scroll_size,
                PAUSED=(not self.update),

                POS=self.object_info()[0],
                VEL=self.object_info()[1],
                ACC=self.object_info()[2],
                SPEED=self.object_info()[3],
                GRABBED=self.object_info()[4],
            )

            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':

    game = Playground()
    game.run()