import pygame

class InputHandler:
    def __init__(self, game):

        self.game = game
    
    def handle_input(self, mouse_pos):
        
        for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    return False
                if event.type == pygame.KEYDOWN:
                    self.handle_keydown(event)
                if event.type == pygame.MOUSEBUTTONDOWN:
                    self.handle_mousebutton_down(event, mouse_pos)
        
        return True
    
    def handle_keydown(self, event):
        if event.key == pygame.K_b:
            self.game.spawn = not self.game.spawn

    def handle_mousebutton_down(self, event, mouse_pos):
        if event.button == 1: # left click
            self.game.spawn_ball(mouse_pos)

        elif event.button == 5: # if scroll down
            self.game.rotate_ball_vel(increase=True)

        elif event.button == 4: # if scroll up
            self.game.rotate_ball_vel(increase=False)