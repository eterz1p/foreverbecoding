
def change_weapon(self, event):
    if event == -1 and self.change < (len(self.weapons) - 1):
        self.change += 1
    elif event == 1 and self.change >= 1:
        self.change -= 1
    self.picked_weapon = self.weapons[self.change]

x = 0

while True:
    for i in range(10000):
        if x >= 20:
            break
        x += 1

    print(x)


