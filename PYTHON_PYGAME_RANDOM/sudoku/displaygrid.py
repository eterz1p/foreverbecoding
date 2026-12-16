import pygame
from pygameutils import *

class Display:
    def __init__(self, cell_size):

        self.cell_size = cell_size
        self.cell_centers_coords = self._calculate_cells_centers()

        # main surf (background)
        self.backgroud_color = 'white'
        self.surface, self.rect = create_surface_and_rect(height=cell_size*9, width=cell_size*9, src_alpha=True, create_rect=True)
        self.surface.fill(self.backgroud_color)

        # grid layer surf
        self.grid_layer_surface, self.grid_layer_rect = create_surface_and_rect(height=cell_size*9, width=cell_size*9, src_alpha=True, create_rect=True)
        self.grid_layer_lines_color = 'black'

        # selection rect
        self.selection_rect_color = 'blue'
        self.selection_rect_surface, self.selection_rect = create_surface_and_rect(height=cell_size, width=cell_size, src_alpha=True, create_rect=True)
        self.selection_rect_surface.fill(self.selection_rect_color)

    def blit_board(self, window: pygame.Surface, dest: tuple[int, int]):
        self.surface.fill(self.backgroud_color) # resets main surface

        self.line_layer()
        window.blit(self.surface, dest)
      
    def draw_squares(self):
        for y in range(3):
            for x in range(3):
                pygame.draw.rect(self.grid_layer_surface, self.grid_layer_lines_color, (x*(3*self.cell_size), y*(3*self.cell_size), self.cell_size*3, self.cell_size*3), 2)

    def draw_lines(self):
        for x in range(8):
            x_value = self.cell_size + (self.cell_size*x)
            pygame.draw.line(self.grid_layer_surface, self.grid_layer_lines_color, (x_value, 0), (x_value, self.cell_size*9))
        for y in range(8):
            y_value = self.cell_size + (self.cell_size*y)
            pygame.draw.line(self.grid_layer_surface, self.grid_layer_lines_color, (0, y_value), (self.cell_size*9, y_value))

    def line_layer(self):
        self.draw_squares()
        self.draw_lines()
        self.surface.blit(self.grid_layer_surface, (0, 0))

    def _calculate_cells_centers(self):
        half_size = self.cell_size // 2
        return {
            (y, x): (x * self.cell_size + half_size, y * self.cell_size + half_size)
            for x in range(9) for y in range(9)
        }


