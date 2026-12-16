class Particle:
    def __init__(self, row ,col):
        self.row = row
        self.col = col

    def update_particle(self, row, col):
        self.row = row
        self.col = col

particle_one = Particle(9, 9)
particle_two = Particle(3, 4)

particles = {(9, 9): particle_one, (3, 4): particle_two}

new_particles = {}

for (x, y), particle in particles.items():
    new_x = x+1
    new_y = y+1
    particle.update_particle(new_x, new_y)
    new_particles[(new_x, new_y)] = particle

particles = new_particles


