import pygame

class InputHandler:
    def __init__(self, game):

        self.game = game
    
    def handle_input(self):
        
        for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    return False
                if event.type == pygame.KEYDOWN:
                    self.handle_keydown(event)
        
        return True
    
    def handle_keydown(self, event):
        if event.key == pygame.K_r:
            self.game.reset()
    
