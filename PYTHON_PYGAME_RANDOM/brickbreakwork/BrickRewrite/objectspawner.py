import pygame
from physicsutils import *
from settings import *
vec = pygame.math.Vector2

class ObjectSpawner:
    def __init__(self, ball_list, bricks_list):
        
        self.spawn_toggle = True # Start as false
        self.throw_vector = vec(0, -1) # Start vector up

        self.line_color = SPAWN_LINE_COLOR
        self.line_length = SPAWN_LINE_LENGTH
        self.throw_strenght = BALL_THROW_STRENGHT
        self.rotation_value = SPAWN_ANGLE_ROTATION

        self.objects = {}
        self.selected_object = None

        self.ball_list = ball_list
        self.bricks_list = bricks_list

        self.numerical_keys = {pygame.K_1: 1,
                               pygame.K_2: 2,
                               pygame.K_3: 3,
                               pygame.K_4: 4,
                               pygame.K_5: 5,
                               pygame.K_6: 6,
                               pygame.K_7: 7,
                               pygame.K_8: 8,
                               pygame.K_9: 9,}
        
    def add_object(self, obj: object, obj_id: str):
        self.objects[obj_id] = obj

    def toggle_spawn(self, event_key):
        if event_key == pygame.K_BACKSLASH:
            self.spawn_toggle = not self.spawn_toggle
            print(f"Spawn: {self.spawn_toggle}")

    def pick_object(self, event_key):
        if not self.spawn_toggle:
            return
        
        if event_key in self.numerical_keys:

            index = self.numerical_keys[event_key] - 1
            key_list = list(self.objects.keys())

            if 0 <= index < len(key_list):
                self.selected_object = self.objects[key_list[index]]
                print(f"Selected object: {key_list[index]}")
            else:
                self.selected_object = None
                print("Invalid index! Selected object set to none!")     
    
    def spawn(self, mouse_pos: tuple[int, int], event_button):
        if not self.spawn_toggle:
            return
        
        if event_button == 1: # if left click

            if self.selected_object is None:
                print("Object not seleceted!")
                return

            if self.objects['ball'] == self.selected_object:
                object = self.selected_object(size=(DEFAULT_BALL_SIZE, DEFAULT_BALL_SIZE),
                                              color=BALL_COLOR, 
                                              position=mouse_pos)
                
                if self.throw_strenght > 0:
                    object.apply_force(scale_vector(self.throw_vector, self.throw_strenght))

            self.ball_list.append(object)

    def draw_spawn_vector(self, window, mouse_pos: tuple[int, int]):
        if not self.spawn_toggle:
            return
        
        if self.objects['ball'] != self.selected_object:
            return 
        
        mouse_vec = vec(mouse_pos)
        scaled_throw_vector = scale_vector(self.throw_vector, self.line_length)
        rotation_vector = scaled_throw_vector + mouse_vec
        pygame.draw.line(window, self.line_color, mouse_pos, rotation_vector)

    def rotate_spawn_vector(self, event_button):
        if not self.spawn_toggle:
            return
        
        if self.objects['ball'] != self.selected_object or event_button not in (4, 5):
            return 

        angle = self.rotation_value if event_button == 5 else - self.rotation_value
        rotate_and_normalize_ip(self.throw_vector, angle) 