import pygame
import helper_functions as hf

class HighLight:
    
    def grid_highlight_switcher(self, rects, cells, pos):
        for coord, rect in rects.items():
                if cells[coord].occupied:
                    cells[coord].highlight = False
                elif rect.collidepoint(pos):
                    cells[coord].highlight = True
                elif not rect.collidepoint(pos):
                    cells[coord].highlight = False
             
    def grid_highlight_drawer(self, screen, cells, highlight_rect, color):
        for coord, cell in cells.items():
            if cell.highlight:
                self.draw_highlight_rect(screen, coord, highlight_rect, color)

    def draw_highlight_rect(self, screen, coord, highlight_rect, color):
        rect = highlight_rect[coord]
        pygame.draw.rect(screen, color, rect)




        

        

