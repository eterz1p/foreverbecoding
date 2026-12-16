from survey import AnonymousSurvey

#Define a question and make a survey
question = "Jakim pojazdem najczesciej sie poruszasz?"
vehicle_survey = AnonymousSurvey(question)

#collects answers
vehicle_survey.show_question()
print("type 'q' to quit survey and show results!")
while True:
    answer = input()
    if answer == 'q':
        break
    else:
        vehicle_survey.store_responses(answer)

#shows answers
vehicle_survey.show_responses()