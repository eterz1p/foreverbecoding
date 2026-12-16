#include <stdio.h>
#include <unistd.h>

// Process state enumeration
typedef enum {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
} ProcessState;

// Process Control Block (Simplified)
typedef struct {
    int pid;
    ProcessState state;
    int priority;
} PCB;

// Function to simulate state transition
void transition_state(PCB *process, ProcessState new_state) {
    printf("Transitioning Process %d: %d -> %d\n", 
           process->pid, process->state, new_state);
    process->state = new_state;
}

int main() {
    PCB process;
    process.pid = getpid();
    process.state = NEW;
    process.priority = 5;

    // Simulating state transitions
    transition_state(&process, READY);
    
    transition_state(&process, RUNNING);
    
    transition_state(&process, WAITING);
    
    transition_state(&process, READY);
    
    transition_state(&process, TERMINATED);

    return 0;
}
