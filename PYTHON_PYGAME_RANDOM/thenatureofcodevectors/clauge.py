import pygame

WINDOW_WIDTH = 600
WINDOW_HEIGHT = 400
FPS = 144

class Wektory:
    def __init__(self, pos_x, pos_y):
        self.pos = pygame.math.Vector2(pos_x, pos_y)
    
    def update_pos(self, mouse_pos):
        self.pos.x = mouse_pos[0]
        self.pos.y = mouse_pos[1]
        
    def update_vector(self, pos_x, pos_y):
        self.pos.x = pos_x
        self.pos.y = pos_y

    def scale_down(self):
        if self.pos.length() != 0:
            self.pos *= 0.5

    def scale_up(self):
        if self.pos.length() != 0:
            self.pos *= 2

class Game:
    def __init__(self):
        self._pygame_init()
        
    def _pygame_init(self):
        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        self.clock = pygame.time.Clock()
        
    def run(self):
        center_vector = Wektory(WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2)
        mouse_vector = Wektory(0, 0)
        translated_vector = Wektory(0, 0)
        
        running = True
        while running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    running = False
                elif event.type == pygame.MOUSEBUTTONDOWN:
                    if event.button == 1:  # Left click to scale down
                        translated_vector.scale_down()
                    elif event.button == 3:  # Right click to scale up
                        translated_vector.scale_up()
            
            # Update mouse position
            mouse_vector.update_pos(mouse_pos)
            
            # Calculate vector relative to center
            translated_vector.pos = mouse_vector.pos - center_vector.pos
            
            # Draw
            self.window.fill('grey18')
            
            # Draw center point
            pygame.draw.circle(self.window, 'white', (WINDOW_WIDTH // 2, WINDOW_HEIGHT // 2), 5)
            
            # Draw vector from center
            pygame.draw.line(
                self.window, 
                'red', 
                center_vector.pos,  # Start at center
                center_vector.pos + translated_vector.pos,  # End at translated position
                5
            )
            
            pygame.display.flip()
            
        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()