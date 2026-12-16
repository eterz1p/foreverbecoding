class AnonymousSurvey:
    """Collects anonymous answers to the survey"""

    def __init__(self, question):
        """Store a question and prepare to store responses"""
        self.question = question
        self.responses = []

    def show_question(self):
        """Shows question"""
        print(self.question)
    
    def store_responses(self, new_response):
        """Stores response in a list"""
        self.responses.append(new_response)

    def show_responses(self):
        """Show all responses that have been given"""
        print("Those are all resposnes collected:")
        if self.responses:
            for response in self.responses:
                print(f"- {response}")
        else:
            print("Brak Danych")        


    
