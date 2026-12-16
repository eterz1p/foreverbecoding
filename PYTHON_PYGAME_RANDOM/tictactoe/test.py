

board = [0, 0, 0,
         0, 0, 0,
         0, 0, 0,]

turn = []




def result_of_action(move=8):
    current_player = 1
    temp_board = board
    temp_board[move] = current_player
    


cos = result_of_action()
print(cos)


def current_player(self):
    if len(self.turn) == 0:
        print("X zaczyna pierwszy")
        current_player = self.x
    elif self.turn[-1] == self.x:
        print("kolej O")
        current_player = self.o
    elif self.turn[-1] == self.o:
        print("kolej X")
        current_player = self.x
    return current_player



print(max(5,10))

player_1 = -1
player_2 = +1
    
x = -player_1
y = -player_2

print(x, y)

print(0%2)

        





    

