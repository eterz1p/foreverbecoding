import pygame

def mouse_pos():
    pos = pygame.mouse.get_pos()
    return pos

def iterate_board(board):
    for x in range(len(board)):
        for y in range(len(board[x])):
            yield x, y

