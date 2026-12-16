# Próba stworzenia linked listy

class Node:
    def __init__(self, data=None):  
        self.data = data
        self.next = None

class LinkedList:
    def __init__(self):
        self.head = Node()

    def dodaj(self, data):
        """Funkcja dodajaca element na koniec linked listy"""
        new_node = Node(data)
        current = self.head
        while current.next != None:
            current = current.next
        current.next = new_node

    def length(self):
        """Sprawdza dlugosc lined listy"""
        current = self.head
        total = 0
        while current.next != None:
            total += 1
            current = current.next
        return total
    
    def display(self):
        """Wyswietla zawartosc linekd listy"""
        elements = []
        current_node = self.head
        while current_node != None:
            current_node = current_node.next
            elements.append(current_node.data)
        print(elements)


            


