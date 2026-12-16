from random import choice

class Particle:
    def __init__(self, row ,col):
        self.row = row
        self.col = col

    def update_particle(self, row, col):
        self.row = row
        self.col = col

class Sand(Particle):
    def __init__(self, row, col):
        super().__init__(row, col)

        self.color = choice(['khaki', 'khaki1', 'khaki2', 'khaki3', 'khaki4'])