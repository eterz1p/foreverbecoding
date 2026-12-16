import pygame
from random import randint
from collections import deque
import math
import time

BACKGROUD_COLOR = '#222831'
BOMB_COLOR = 'red'
FPS = 60

BOARD_SIZE_ROWS = 8
BOARD_SIZE_COLS = 8
CELL_SIZE = 32

WINDOW_WIDTH = CELL_SIZE  * BOARD_SIZE_COLS
WINDOW_HEIGHT = CELL_SIZE * (BOARD_SIZE_ROWS + 2) # 2 padding for display stuff on the bottom
CELL_SIZE = 32
FONT_SIZE = 32
NUMBER_COLORS = {1: 'blue', 2: 'green', 3: 'red', 4: 'blue', 5: 'red', 6: 'blue', 7: 'black', 8: 'grey'}
NEIGHBOURS = [(-1, -1), (-1, 0), (-1, +1), (0, +1), (+1, +1), (+1, 0), (+1, -1), (0, -1)]

class Cell:
    def __init__(self):

        self.is_mine = False
        self.is_revealed = False
        self.clickable = True
        self.flag_state = 0
        self.adjacent_mines = 0

    def reveal(self):
        if not self.flag_state and self.clickable:
            self.is_revealed = True

    def toggle_flag(self):
        if not self.is_revealed and self.clickable:
            self.flag_state = (self.flag_state + 1) % 3

    def place_mine(self):
        self.is_mine = True

    def add_adjacent_mine(self):
        self.adjacent_mines += 1

    def get_adjacent_mines(self):
        return self.adjacent_mines
    
    def is_cell_blank(self):
        return not self.is_mine and not self.adjacent_mines and not self.flag_state

    def clicked_mine(self):
        return self.is_mine and self.is_revealed

    def flaged_mine(self):
        return self.flag_state == 1 and self.is_mine

    def reset_cell_state(self):
        self.is_mine = False
        self.is_revealed = False
        self.clickable = True
        self.flag_state = 0
        self.adjacent_mines = 0

class Render:
    def __init__(self, rows, cols):

        self.font = pygame.font.SysFont(None, size=FONT_SIZE)
        self.rows = rows
        self.cols = cols
        self.text_padding = 3
        self.x_offset = 8
        self.centers = {}
    
    def draw_grid(self, cells, window):
        for row, rowOfcells in enumerate(cells):
            for col, cell in enumerate(rowOfcells):
                color = 'grey17' if cell.is_revealed else 'grey24'
                rect = pygame.draw.rect(window, color, ((col*CELL_SIZE), (row*CELL_SIZE), CELL_SIZE, CELL_SIZE))
                self._create_centers_dict(row, col, rect.center)

    def draw_lines(self, window):
        for x in range(1, self.cols):
            pygame.draw.line(window, 'black', (x*CELL_SIZE, 0), (x*CELL_SIZE, self.rows*CELL_SIZE), 2)
        for y in range(1, self.rows+1):
            pygame.draw.line(window, 'black', (0, y*CELL_SIZE), (self.cols*CELL_SIZE, y*CELL_SIZE), 2)

    def _create_centers_dict(self, row, col, rect_center):
        if len(self.centers) < (self.rows * self.cols):
            self.centers[(row, col)] = rect_center

    def _render_number(self, cell, pos_x, pos_y, window):
        number = self.font.render(str(cell.adjacent_mines), True, NUMBER_COLORS[cell.adjacent_mines])
        window.blit(number, self._get_surf_rect(pos_x, pos_y, number))

    def _render_mine(self, pos_x, pos_y, window):
        mine = self.font.render('#', True, BOMB_COLOR)
        window.blit(mine, self._get_surf_rect(pos_x, pos_y, mine))

    def _render_cell_flag(self, cell, pos_x, pos_y, window):
        if cell.flag_state == 1:
            symbol = self.font.render('F', True, 'YELLOW')
        elif cell.flag_state == 2:
            symbol = self.font.render('?', True, 'BLACK')

        window.blit(symbol, self._get_surf_rect(pos_x, pos_y, symbol))

    def _render_false_flag(self, pos_x, pos_y, window):
        pygame.draw.line(window, 'RED', (pos_x, pos_y), (pos_x-self.x_offset, pos_y-self.x_offset), 5)
        pygame.draw.line(window, 'RED', (pos_x, pos_y), (pos_x+self.x_offset, pos_y-self.x_offset), 5)
        pygame.draw.line(window, 'RED', (pos_x, pos_y), (pos_x-self.x_offset, pos_y+self.x_offset), 5)
        pygame.draw.line(window, 'RED', (pos_x, pos_y), (pos_x+self.x_offset, pos_y+self.x_offset), 5)

    def _get_surf_rect(self, pos_x, pos_y, surface):
        return surface.get_rect(center=(pos_x, pos_y + self.text_padding))

    def render_objects(self, cells, game_over, window):
        for row in range(len(cells)):
            for col in range(len(cells[0])):
                cell = cells[row][col]
                pos_x, pos_y = self.centers[row, col]

                if cell.adjacent_mines and cell.is_revealed:
                    self._render_number(cell, pos_x, pos_y, window)

                if cell.is_mine and cell.is_revealed:
                    self._render_mine(pos_x, pos_y, window)

                if cell.flag_state and not cell.is_revealed:
                    self._render_cell_flag(cell, pos_x, pos_y, window)

                if game_over and cell.flag_state == 1 and not cell.is_mine:
                    self._render_false_flag(pos_x, pos_y, window)

class Board:
    def __init__(self, rows, cols):

        self.rows = rows
        self.cols = cols
        self.cells = [[Cell() for _ in range(cols)] for _ in range(rows)]
        self.first_click = True

        if self.cols == 8:
            self.total_bombs = 10
        elif self.cols == 16:
            self.total_bombs = 40
        elif self.cols == 30:
            self.total_bombs = 99

        self.remaining_bombs = self.total_bombs

    def click_in_bounds(self, row, col):
        return (0 <= row < len(self.cells) and 0 <= col < len(self.cells[0]))
        
    def create_safe_space(self, row, col):
        safe_space = []
        rows, cols = len(self.cells), len(self.cells[0])
        safe_space.append((row, col))
        for dr, dc in NEIGHBOURS:
            nr, nc = row + dr, col + dc
            if 0 <= nr < rows and 0 <= nc < cols:
                safe_space.append((nr, nc))
        return safe_space
    
    def place_random_bombs(self, safe_space):
        bombs = 0
        while bombs < self.total_bombs:
            row = randint(0, self.rows - 1)
            col = randint(0, self.cols - 1)
            if not self.cells[row][col].is_mine and (row, col) not in safe_space:
                self.cells[row][col].place_mine()
                bombs += 1

    def calculate_adjacent_mines(self):
        for row, rowOfCells in enumerate(self.cells):
            for col, cell in enumerate(rowOfCells):
                if not cell.is_mine:
                    for dr, dc in NEIGHBOURS:
                        nr, nc = row + dr, col + dc
                        if 0 <= nr < len(self.cells) and 0 <= nc < len(self.cells[0]) and self.cells[nr][nc].is_mine:
                            self.cells[row][col].add_adjacent_mine()

    def count_remaining_mines(self):
        count = sum(cell.flag_state == 1 for row in self.cells for cell in row)
        self.remaining_bombs = self.total_bombs - count

    def game_over(self):
        for row in self.cells:
            for cell in row:
                if cell.clicked_mine():
                    self._reveal_all_mines()
                    self._block_click()
                    return True
        return False

    def win(self):
        count = sum(cell.flaged_mine() for row in self.cells for cell in row)
        if count == self.total_bombs:
            self._block_click()
            return True
        return False

    def end_state(self):
        return self.win() or self.game_over()

    def _reveal_all_mines(self):
        for row in self.cells:
            for cell in row:
                if cell.is_mine and not cell.flag_state == 1:
                    cell.flag_state = 0
                    cell.reveal()
        self._block_click()

    def _block_click(self):
        for row in self.cells:
            for cell in row:
                cell.clickable = False

    def reset_board(self):
        for row in self.cells:
            for cell in row:
                cell.reset_cell_state()
                self.first_click = True
        return 0
 
    def _count_revaled(self): # currently not used
        revaled = 0
        for row in range(len(self.cells)):
            for col in range(len(self.cells[0])):
                if self.cells[row][col].is_revealed:
                    revaled += 1
        return revaled
    
    def _count_bombs(self): # currentyl not used
        bomb_counter = 0
        for row in range(len(self.cells)):
            for col in range(len(self.cells[0])):
                if self.cells[row][col].is_mine:
                    bomb_counter += 1
        return bomb_counter

    def handle_first_click(self, row, col):
        self.place_random_bombs(self.create_safe_space(row, col))
        self.calculate_adjacent_mines()
        self.bfs_reveal_cells(row, col)    

    def bfs_reveal_cells(self, row, col):

        queue = deque()
        visited = set()
        queue.append((row, col))

        while queue:
            r, c = queue.popleft()
            if (r, c) in visited:
                continue
            visited.add((r, c))

            if not (0 <= r < self.rows and 0 <= c < self.cols):
                continue

            cell = self.cells[r][c]

            if cell.adjacent_mines:
                cell.reveal()

            if not cell.is_cell_blank():
                continue

            cell.reveal()

            # Add neighbors (up, down, left, right and diagonals)
            queue.append((r + 1, c))
            queue.append((r - 1, c))
            queue.append((r, c + 1))
            queue.append((r, c - 1))
            queue.append((r - 1, c- 1))
            queue.append((r - 1, c + 1))
            queue.append((r + 1, c + 1))
            queue.append((r+ 1, c - 1))

class Button:
    def __init__(self, font, text, bg_color, txt_color, hl_color, pos, highlight=True, topright=True):
        
        self.font = font
        self.text = text
        self.pos = pos
        self.topright = topright
        self.border_line_width = 5
        self.highlight = highlight

        # Colors
        self.bg_color = bg_color
        self.txt_color = txt_color
        self.hl_color = hl_color

    def draw_button(self, mouse_pos, window):
        self.button = self.font.render(self.text, True, self.txt_color, self.bg_color)
        if self.topright:
            self.button_rect = self.button.get_rect(topright = self.pos)
        else:
            self.button_rect = self.button.get_rect(center = self.pos)
        points = self._get_border_lines()
        pygame.draw.lines(window, 'black', True, points, self.border_line_width)
        if self.highlight:
            self._hoover_highlight(mouse_pos, points, window)
        window.blit(self.button, self.button_rect)

    def move_button(self, y_offset, window):
        self.pos = (window.width-90, window.height-y_offset)

    def move_announcement(self, window):
        self.pos = (window.get_rect().centerx, window.get_rect().centery - 30)

    def change_text(self, text):
        self.text = text

    def _hoover_highlight(self, mouse_pos, points, window):
        if self.button_rect.collidepoint(mouse_pos[0], mouse_pos[1]):
            pygame.draw.lines(window, 'white', True, points, self.border_line_width)

    def _get_border_lines(self):
        """ Unpacks 4 corners of the button into separate points"""
        tl_point, tr_point = self.button_rect.topleft, self.button_rect.topright, 
        br_point, bl_point = self.button_rect.bottomright, self.button_rect.bottomleft

        tl_point_x, tl_point_y = tl_point
        tr_point_x, tr_point_y = tr_point
        br_point_x, br_point_y = br_point
        bl_point_x, bl_point_y = bl_point

        points = [(tl_point_x, tl_point_y),
                  (tr_point_x, tr_point_y),
                  (br_point_x, br_point_y),
                  (bl_point_x, bl_point_y)]
        
        return points

class HudRender:
    def __init__(self, color, font, window):
               
        self.font = font
        self.window = window
        self.color = color
        self.y_offset = -5

    def _render_mine_counter(self, digit):
        self.mine_counter = self.font.render(str(digit).zfill(2), True, self.color)
        self.mine_counter_rect = self.mine_counter.get_rect(bottomleft = self.window.get_rect().bottomleft).move(+5, self.y_offset)
        self.window.blit(self.mine_counter, self.mine_counter_rect)

    def _render_timer(self, digit):
        self.time_counter = self.font.render(str(digit).zfill(3), True, self.color)
        self.time_counter_rect = self.time_counter.get_rect(bottomright = self.window.get_rect().bottomright).move(-5, self.y_offset)
        self.window.blit(self.time_counter, self.time_counter_rect)

    def render_counters(self, mine_digit, time_digit):
        self._render_mine_counter(mine_digit)
        self._render_timer(time_digit)

class Game:
    def __init__(self):

        pygame.init()
        self.window = pygame.display.set_mode((WINDOW_WIDTH, WINDOW_HEIGHT))
        pygame.display.set_caption("Minesweeper")
        self.clock = pygame.time.Clock()
        self.running = True

        self.seconds = 0
        self.start_time = 0
        self.difficulty_value = 0

        # Difficulties (first two ints determine the size of the board, tuple calculates window resolution)
        self.difficulties = {0: [8, 8, (CELL_SIZE*8, CELL_SIZE*10)],
                             1: [16, 16, (CELL_SIZE*16, CELL_SIZE*18)],
                             2: [16, 30, (CELL_SIZE*30, CELL_SIZE*18)]}

        # Fonts
        self.font_path = 'font/DS-DIGIT.TTF'
        self.font_counters = pygame.font.Font(self.font_path, 50)
        self.font_buttons = pygame.font.Font(self.font_path, 22)
        self.font_announcements = pygame.font.Font(self.font_path, 40)
        
        # Game components
        self.board = Board(BOARD_SIZE_ROWS, BOARD_SIZE_COLS)
        self.render = Render(BOARD_SIZE_ROWS, BOARD_SIZE_COLS)
        self.counters = HudRender('red', self.font_counters, self.window)
        
        self.reset_button = Button(self.font_buttons, ' reset ', '#004D40', '#E0E0E0', '#004D40', (self.window.width-90, self.window.height-28), highlight=True)
        self.difficulty_button = Button(self.font_buttons, ' easy ', '#004D40', '#E0E0E0', '#004D40', (self.window.width-90, self.window.height-58), highlight=True)

        self.announcement = Button(self.font_announcements, '', '#004D40', '#E0E0E0', '#004D40', (self.window.get_rect().centerx, self.window.get_rect().centery-30), highlight=False, topright=False)

    def get_clicked_cell(self, mouse_pos):
        col = math.floor(mouse_pos[0] / CELL_SIZE)
        row = math.floor(mouse_pos[1] / CELL_SIZE)
        return row, col
    
    def _toggle_difficulty_value(self):
        self.difficulty_value = (self.difficulty_value + 1) % 3

    def handle_clicks(self, row, col, event_button):
        if not self.board.click_in_bounds(row, col):
            return
        cell = self.board.cells[row][col]
        if event_button == 1:
            if self.board.first_click:
                self.first_click(row, col)
                self.board.first_click = False
            elif cell.is_cell_blank():
                self.board.bfs_reveal_cells(row, col)
            else:
                cell.reveal()
        elif event_button == 3:
            cell.toggle_flag()

    def first_click(self, row, col):
        self.board.handle_first_click(row, col)
        self.start_time = time.time()

    def timer(self):
        if not self.board.end_state():
            if self.board.first_click:
                self.seconds = 0
            elif not self.board.first_click and self.seconds < 1000:
                self.seconds = time.time() - self.start_time
            elif self.seconds >= 999:
                self.start_time = time.time()
                self.seconds = 0

    def change_difficulty_button_text(self):
        if self.difficulty_value == 0:
            self.difficulty_button.change_text(' easy ')
        elif self.difficulty_value == 1:
            self.difficulty_button.change_text(' intermediate ')
        elif self.difficulty_value == 2:
            self.difficulty_button.change_text(' expert ')

    def toggle_difficulty(self):
        self._toggle_difficulty_value()
        rows, cols, dimensions = self.difficulties[self.difficulty_value]
        self.board = Board(rows, cols)
        self.render = Render(rows, cols)
        self.window = pygame.display.set_mode(dimensions)

    def update_button_positions(self):
        self.change_difficulty_button_text()
        self.difficulty_button.move_button(58, self.window)
        self.reset_button.move_button(28, self.window)


    def run(self):
        while self.running:
            mouse_pos = pygame.mouse.get_pos()
            dt = self.clock.tick(FPS) / 1000
            for event in pygame.event.get():
                if event.type == pygame.QUIT:
                    self.running = False
                if event.type == pygame.MOUSEBUTTONDOWN:
                    row, col = self.get_clicked_cell(mouse_pos)
                    self.handle_clicks(row, col, event.button)
                if event.type == pygame.MOUSEBUTTONUP and event.button == 1:
                    if self.reset_button.button_rect.collidepoint(mouse_pos):
                        self.board.reset_board()
                    if self.difficulty_button.button_rect.collidepoint(mouse_pos):
                        self.toggle_difficulty()
                        self.update_button_positions()

            # updates
            self.board.count_remaining_mines()

            # render
            self.window.fill(BACKGROUD_COLOR)
            self.render.draw_grid(self.board.cells, self.window)
            self.render.draw_lines(self.window)
            self.render.render_objects(self.board.cells, self.board.game_over(), self.window)
            self.counters.render_counters(self.board.remaining_bombs, int(self.seconds))
            self.reset_button.draw_button(mouse_pos, self.window)
            self.difficulty_button.draw_button(mouse_pos, self.window)

            if self.board.game_over():
                self.announcement.change_text(' you lost ')
                self.announcement.move_announcement(self.window)
                self.announcement.draw_button(mouse_pos, self.window)
            if self.board.win():
                self.announcement.change_text(' you won ')
                self.announcement.move_announcement(self.window)
                self.announcement.draw_button(mouse_pos, self.window)

            self.timer()

            pygame.display.flip()

        pygame.quit()

if __name__ == '__main__':
    game = Game()
    game.run()