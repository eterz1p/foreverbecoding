class InfoDisplay:
    def __init__(self):
        self.surf = pygame.Surface((200, 300), pygame.SRCALPHA)
        self.background_color = (0, 0, 0, 80)
        self.font = pygame.font.Font('font/font.ttf', 20)
        self.font_color = (255, 255, 255, 255)
        
        # Define display configurations
        self.display_configs = {
            'FPS': {'format': 'FPS: {}', 'position': (10, 10)},
            'POSITION': {'format': 'Position: {}', 'position': (10, 40)}
        }
    
    def _render_font(self, label: str, value) -> tuple:
        """Render a single info item and return surface with its position"""
        config = self.display_configs[label]
        text = config['format'].format(value)
        surface = self.font.render(text, True, self.font_color)
        return surface, config['position']
    
    def update_counters(self, **info_values):
        """
        Update all counters based on provided keyword arguments
        Example: update_counters(fps=60, position=(100, 200))
        """
        return [
            self._render_font(label, value)
            for label, value in info_values.items()
            if label in self.display_configs
        ]
    
    def show(self, window, **info_values):
        self.surf.fill(self.background_color)
        
        # Render and blit all info items
        for surface, position in self.update_counters(**info_values):
            self.surf.blit(surface, position)
            
        window.blit(self.surf, (100, 100))

# Usage example:
"""
info_display = InfoDisplay()
# In game loop:
info_display.show(
    window,
    fps=current_fps,
    position=player_position
)
"""