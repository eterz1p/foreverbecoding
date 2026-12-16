import helper_functions as hf
from sprites import *

class SpritePlacer:

    scratch_is_placed = False
    
    def place_sprite_by_board_number(self, board, cells, rect_pos_list, groups):
        for x, y in hf.iterate_board(board):
            if board[x][y] == 1 and not cells[f'{x}{y}'].has_sprite:
                X(rect_pos_list[f'{x}{y}'], groups)
                cells[f'{x}{y}'].has_sprite = True
            elif board[x][y] == -1 and not cells[f'{x}{y}'].has_sprite:
                O(rect_pos_list[f'{x}{y}'], groups)
                cells[f'{x}{y}'].has_sprite = True

    def scratch_pos(self, board, index):
        places = [(150.0, 50.0),
                  (150.0, 150.0),
                  (150.0, 250.0),
                  (50.0, 150.0),
                  (150.0, 150.0),
                  (250.0, 150.0),
                  (150.0, 150.0),
                  (150.0, 150.0),
                ]
        if index is not None:
            pos = places[index]
            return pos, index

    def import_rotated_spirtes(self, index):
        if 0 <= index <= 2:
            scratch_image_list = IC.load_multiple_sprites(21, 'images', 'scratch')
            return scratch_image_list
        elif 3 <= index <= 5:
            scratch_image_list = IC.load_multiple_sprites(21, 'images', 'scratch', 270, True)
            return scratch_image_list
        elif index == 6:
            scratch_image_list = IC.load_multiple_sprites(21, 'images', 'scratch', 135, True, True)
            return scratch_image_list
        elif index == 7:
            scratch_image_list = IC.load_multiple_sprites(21, 'images', 'scratch', -135, True, True)
            return scratch_image_list
   
    def place_scratch(self, board, index, groups):
        if self.scratch_pos(board, index) is not None and not SpritePlacer.scratch_is_placed:
            pos, index = self.scratch_pos(board, index)
            sprites = self.import_rotated_spirtes(index)
            Scratch(pos, sprites, groups)
            SpritePlacer.scratch_is_placed = True



                
                



