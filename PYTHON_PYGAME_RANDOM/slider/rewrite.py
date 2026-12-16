import pygame
from pygameutils import *

class Slider:
    def __init__(self, position: tuple[int, int], color: tuple[int, int, int], height: int, width: int, min_value: int, max_value: int):

        # ui settings
        self.color = color
        self.border_width = 2
        self.slider_line_width = 2
        self.line_padding = 10
        self.slider_box_color = (0, 0, 0) #black

        # calculate values of ui elements
        middle_y_value = height // 2 
        start_x_value_on_line = self.line_padding
        end_x_value_on_line = width - self.line_padding
        slider_height = height - (height*0.25)
        slider_width = width - (width*0.95)

        self.line_start_pos = (start_x_value_on_line, middle_y_value)
        self.line_end_pos = (end_x_value_on_line, middle_y_value)

        # create surf and rect and update thier position
        self.surface, self.rect = create_surface_and_rect(height,
                                                          width,
                                                          src_alpha=True,
                                                          create_rect=True)
        self.rect.topleft = position

        # create surf and rect of slider rect
        self.slider_surface, self.slider_rect_relative_to_screen = create_surface_and_rect(slider_height,
                                                                        slider_width,
                                                                        src_alpha=True,
                                                                        create_rect=True)
        self.slider_surface.fill(self.slider_box_color)
        self.slider_rect_relative_to_box = self.slider_rect_relative_to_screen.copy()
        self.slider_rect_relative_to_box.center = self.line_start_pos # sets at the start just uses line pos as such :D

        # mouse dragging functionality
        self.dragging = False
        self.mouse_first_grab_pos_global = None
        self.mouse_first_grab_pos_local = None

        # test
        self.max_slider_value_in_px = end_x_value_on_line - self.line_padding
        print(self.max_slider_value_in_px)

    def update(self, target_surface, mouse_pos):
        """"""""""""""""""""""""""""""
        # reset main surface for redraw
        self.surface.fill((0, 0, 0, 0))

        # draws on top of slider main surface
        self._draw_border_lines()
        self._draw_slider_line()

        # draws on top of slider "object"
        self._draw_slider_borders()
        """"""""""""""""""""""""""""""

        self.follow_mouse(mouse_pos)
        xd = self.convert_range(0, 220, 0, 5, (self.slider_rect_relative_to_box.centerx - self.line_padding))
        print(xd)
        # print(self.slider_rect_relative_to_box.centerx - self.line_padding) # thats the current value in pixels
        
        """"""""""""""""""""""""""""""
        # updates pos of slider rect on screen
        self.slider_rect_relative_to_screen.center = self.slider_position_relative_to_screen()

        # blits slider "object" to the slider main surface
        self.surface.blit(self.slider_surface, self.slider_rect_relative_to_box)

        # blits main surface to the screen or other target surface
        target_surface.blit(self.surface, self.rect)

    def calculate_percentage(self):
        raw_percentage = (self.slider_rect_relative_to_box.centerx - self.line_padding) / self.max_slider_value_in_px
        percentage = max(0, min(raw_percentage * 100, 100))  # Clamping between 0 and 100
        smooth_value = round(360 * raw_percentage, 2)
        print(smooth_value) 


    def convert_range(self, original_start, original_end, new_start, new_end, value):
        scale = (new_end - new_start) / (original_end - original_start)
        return round(new_start + ((value - original_start) * scale))

    def follow_mouse(self, mouse_pos):
        if not self.dragging:
            return
        
        x_move_distance = self.mouse_first_grab_pos_global[0] - mouse_pos[0]

        self.slider_rect_relative_to_box.centerx = (
            self.mouse_first_grab_pos_local - x_move_distance)

        self._keep_in_bounds(self.line_start_pos[0], self.line_end_pos[0])

        
    def _keep_in_bounds(self, min_x_value, max_x_value):
        if self.slider_rect_relative_to_box.centerx < min_x_value:
            self.slider_rect_relative_to_box.centerx = min_x_value

        if self.slider_rect_relative_to_box.centerx > max_x_value:
            self.slider_rect_relative_to_box.centerx = max_x_value

    def check_events(self, event):
        if event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
            if self.slider_rect_relative_to_screen.collidepoint(event.pos):
                self._start_drag(event)

        elif event.type == pygame.MOUSEBUTTONUP and event.button == 1:
            self._end_drag()

    def _start_drag(self, event):
        self.mouse_first_grab_pos_global = event.pos
        self.mouse_first_grab_pos_local = self.slider_rect_relative_to_box.centerx
        self.dragging = True
        
    def _end_drag(self):
        self.mouse_first_grab_pos_global = None
        self.mouse_first_grab_pos_local = None
        self.dragging = False
             
    def change_whole_ui_position(self, new_pos: tuple[int, int]):
        self.rect.topleft = new_pos

    def slider_position_relative_to_screen(self):
        return self.rect.topleft[0] + self.slider_rect_relative_to_box.centerx, self.rect.topleft[1] + self.line_start_pos[1] # y-value ([1]) stays the same 

    def _draw_slider_borders(self):
        pygame.draw.rect(self.slider_surface, self.color, (0, 0, self.slider_surface.get_width(), self.slider_surface.get_height()), self.border_width)

    def _draw_border_lines(self):
        pygame.draw.rect(self.surface, self.color, (0, 0, self.surface.get_width(), self.surface.get_height()), self.border_width)

    def _draw_slider_line(self):
        pygame.draw.line(self.surface, self.color, self.line_start_pos, self.line_end_pos, self.slider_line_width)
