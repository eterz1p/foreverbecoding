class Node:
    def __init__(self, data, next):
        self.data = data
        self.next = next




x = Node(1, Node(2, Node(3, next=None)))

print(x.next.next.data)

