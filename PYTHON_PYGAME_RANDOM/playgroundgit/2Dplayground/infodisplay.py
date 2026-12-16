import pygame

class InfoDisplay:
    def __init__(self, position, font_size=20):

        self.position = position
        self.font_size = font_size
        self.surface = pygame.Surface((400, 300), pygame.SRCALPHA)

        self.background_color = (0, 0, 0, 0)
        self.font_color = (255, 255, 255, 255)

        self.font = pygame.font.Font('font/font.ttf', self.font_size)

    def _render_font(self, name, value):
        return self.font.render(text=f'{name}: {value}', antialias=True, color=self.font_color)

    def _elements_surfaces(self, trimmed_values):
        return [
            self._render_font(name, value)
            for name, value in trimmed_values.items()
        ]
    
    def _blit_positions(self, trimmed_values):
        return [
            (10, 10 + (index*self.font_size))
            for index in range(len(trimmed_values.keys()))
        ]

    def updated_elements(self, trimmed_values):
        return dict(zip(self._elements_surfaces(trimmed_values), self._blit_positions(trimmed_values)))
    
    def show(self, window, **name_value):
        trimmed_values = self.trim_decimal(**name_value)
        self.surface.fill(self.background_color)

        for surface, position in self.updated_elements(trimmed_values).items():
            self.surface.blit(surface, position)

        window.blit(self.surface, self.position)

    def trim_decimal(self, **name_value):
        trimmed_value = {}
        for name, value in name_value.items():
            if isinstance(value, (float)):
                value = round(value, 2)
            elif isinstance(value, pygame.math.Vector2):
                value = ", ".join("{:.2f}".format(num) for num in value)
            trimmed_value[name] = value
        return trimmed_value