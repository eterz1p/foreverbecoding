alien_0 = {'color': 'green', 'points': 5} #dictionary
print(alien_0['color'])
print(alien_0['points'])

points = alien_0['points']
print(f"Well done, you just earned {points} points!")

print(alien_0)
alien_0['x_position'] = 0   #dodawanie do dictionary
alien_0['y_position'] = 25  #dodawanie do dictionary
print(alien_0)

alien_1 = {}
alien_1['color'] = 'red'
alien_1['points'] = 10
print(alien_1)

alien_0['x_position'] = 10  #zmiana value of the key
print(alien_0)