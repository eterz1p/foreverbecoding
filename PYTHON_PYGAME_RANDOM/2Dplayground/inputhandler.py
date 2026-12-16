import pygame
from settings import *

class InputHandler:
    def __init__(self, playground):

        self.playground = playground
        self.mouse_trajectory_points = []

    def handle_input(self, mouse_pos):

        mouse_keys = pygame.mouse.get_pressed()
        left_mouse_pressed = False

        for event in pygame.event.get():

            if event.type == pygame.QUIT:
                return False, left_mouse_pressed
            
            if event.type == pygame.KEYDOWN:
                self._handle_keydown(event)
                
            if event.type == pygame.MOUSEBUTTONDOWN:
                self._handle_mousebutton_down(event, mouse_pos)

            if event.type == pygame.MOUSEBUTTONUP:
                self._handle_mousebutton_up(event, mouse_pos)

        if mouse_keys[0] and self.playground.select:
            left_mouse_pressed = True
            self.collect_trajectory_points()

        return True, left_mouse_pressed

    def _handle_keydown(self, event):
        if event.key == pygame.K_SPACE:
            self.playground.update = not self.playground.update
        if event.key == pygame.K_r:
            self.playground.Objects.clear()
            self.playground.Selected_Object = None
        if event.key == pygame.K_q:
            self.playground.select = not self.playground.select

    def _handle_mousebutton_down(self, event, mouse_pos):
        self._select_object(event, mouse_pos)
        self._adjust_scroll_size(event)
        
    def _check_mouse_collide(self, mouse_pos):
        for object in self.playground.Objects:
            if object.rect.collidepoint(mouse_pos):
                return object
        return False

    def _select_object(self, event, mouse_pos):
        if event.button == 3:
            collided_object = self._check_mouse_collide(mouse_pos)
            if collided_object:
                self.playground.Selected_Object = collided_object
            else: 
                self.playground.Selected_Object = None

    def collect_trajectory_points(self):
        if len(self.mouse_trajectory_points) >= 20:
            self.mouse_trajectory_points.pop(0)
        self.mouse_trajectory_points.append(pygame.mouse.get_pos())

    def _adjust_scroll_size(self, event):
        if event.button == 4:
            self.playground.scroll_size += 1
        elif event.button == 5:
            self.playground.scroll_size -= 1
        self.playground.scroll_size = max(MIN_SCROLL_SIZE, min(self.playground.scroll_size, MAX_SCROLL_SIZE))

    def _handle_mousebutton_up(self, event, mouse_pos):
        if event.button == 1 and not self.playground.select:
            
            self.playground.load_object(
                mouse_pos,
                self.playground.scroll_size, 
                self.playground.picked_color
            )
