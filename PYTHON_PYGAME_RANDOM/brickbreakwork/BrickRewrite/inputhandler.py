import pygame

class InputHandler:
    def __init__(self, game):

        self.game = game
        self.running = True
    
    def handle_input(self, mouse_pos):
        
        for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.KEYDOWN:
                    self.handle_keydown(event)
                if event.type == pygame.MOUSEBUTTONDOWN:
                    self.handle_mousebutton_down(event, mouse_pos)
        
        return self.running
    
    def handle_keydown(self, event):
        if event.key == pygame.K_ESCAPE:
            self.running = False
        self.game.object_spawner.pick_object(event.key)
        self.game.object_spawner.toggle_spawn(event.key)

    def handle_mousebutton_down(self, event, mouse_pos):
        self.game.object_spawner.spawn(mouse_pos, event.button)
        self.game.object_spawner.rotate_spawn_vector(event.button)


