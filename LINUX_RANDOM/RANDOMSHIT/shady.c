#include <stdio.h>
#include <stdbool.h>

typedef enum {
    ACTION_MOVE_FORWARD = 1,
    ACTION_MOVE_BACKWARD,
    ACTION_MOVE_LEFT,
    ACTION_MOVE_RIGHT,
    ACTION_COUNT
} GameAction;

typedef struct s_input_state {
    bool actions[ACTION_COUNT - 1];
} InputState;

static InputState i_state = {
    .actions = {0},
};

int main(void)
{
    for (int i = 0; i < ACTION_COUNT; i++)
        printf("%d", i_state.actions[i]); 

    return 0;
}


