aliens = []
for alien_number in range(30):
    new_alien = {'color': 'red', 'speed': 'slow', 'health': 30}
    aliens.append(new_alien)
for alien in aliens[:3]:
    if alien['color'] == 'red':
        alien['color'] = 'green'
        alien['speed'] = 'medium'
        alien['health'] = 35
for alien in aliens[:5]:
    print(alien)
print(f"Total number of aliens created is {len(aliens)}")