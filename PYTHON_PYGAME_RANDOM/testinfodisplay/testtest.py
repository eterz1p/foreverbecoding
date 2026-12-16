import pygame

class InfoDisplay:
    def __init__(self, position, font_size=20):

        self.position = position
        self.font_size = font_size
        self.surface = pygame.Surface((200, 300), pygame.SRCALPHA)

        self.background_color = (0, 0, 0, 120)
        self.font_color = (255, 255, 255, 255)

        self.font = pygame.font.Font('font/font.ttf', self.font_size)

    def _render_font(self, name, value):
        return self.font.render(text=f'{name}: {value}', antialias=True, color=self.font_color)

    def _elements_surfaces(self, **name_value):
        return [
            self._render_font(name, value)
            for name, value in name_value.items()
        ]
    
    def _blit_positions(self, **name_value):
        return [
            (10, 10 + (index*self.font_size))
            for index in range(len(name_value.keys()))
        ]

    def updated_elements(self, **name_value):
        return dict(zip(self._elements_surfaces(**name_value), self._blit_positions(**name_value)))
    
    def show(self, window, **name_value):
        self.surface.fill(self.background_color)

        for surface, position in self.updated_elements(**name_value):
            self.surface.blit(surface, position)

        window.blit(self.surface, self.position)


self.cache = {}

def _render_font(self, name, value):
    key = f'{name}:{value}'
    if key not in self.cache:
        self.cache[key] = self.font.render(
            text=f'{name}: {value}', 
            antialias=self.antialias, 
            color=self.font_color
        )
    return self.cache[key] # to do



 
  
pygame.init()

info = InfoDisplay((100, 100), 20)

print(info.updated_elements(fps=10, tokarka=20))

pygame.quit()