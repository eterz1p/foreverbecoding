class Employee:
    """Class representing and employee"""

    def __init__(self, first, last, salary):
        """Opisuje podstawowe cechy pracownika"""
        self.first = first
        self.last = last
        self.salary = salary

    def give_raise(self, bonus=5000):
        """Raises annual salary by 5000"""
        self.salary += bonus