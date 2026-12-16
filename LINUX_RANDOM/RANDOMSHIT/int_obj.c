#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OBJECTS 100
#define GL_WINDOW_TARGET 1
#define GL_OPTION_WIDTH 1
#define GL_OPTION_HEIGHT 2

// This represents the actual object data
typedef struct {
    int width;
    int height;
    char name[64];
    int active;  // 1 if object exists, 0 if deleted
} WindowObject;

// Global state (like OpenGL's internal state)
static WindowObject objects[MAX_OBJECTS];
static unsigned int next_id = 1;  // Start from 1, 0 means "no object"
static unsigned int current_bound_object = 0;  // Currently bound object ID

// Generate a new object and return its ID
void glGenObject(int count, unsigned int* ids) {
    for (int i = 0; i < count && next_id < MAX_OBJECTS; i++) {
        // Find next available slot
        while (next_id < MAX_OBJECTS && objects[next_id].active) {
            next_id++;
        }
        
        if (next_id < MAX_OBJECTS) {
            // Initialize the object
            objects[next_id].width = 640;   // default values
            objects[next_id].height = 480;
            sprintf(objects[next_id].name, "Window_%d", next_id);
            objects[next_id].active = 1;
            
            ids[i] = next_id;
            printf("Created object with ID: %d\n", next_id);
            next_id++;
        }
    }
}

// Bind an object to the current context
void glBindObject(unsigned int target, unsigned int id) {
    if (target == GL_WINDOW_TARGET) {
        if (id == 0) {
            current_bound_object = 0;
            printf("Unbound object (set to default)\n");
        } else if (id < MAX_OBJECTS && objects[id].active) {
            current_bound_object = id;
            printf("Bound object ID: %d\n", id);
        } else {
            printf("Error: Invalid object ID: %d\n", id);
        }
    }
}

// Set properties of the currently bound object
void glSetObjectOption(unsigned int target, unsigned int option, int value) {
    if (target == GL_WINDOW_TARGET && current_bound_object != 0) {
        WindowObject* obj = &objects[current_bound_object];
        
        switch (option) {
            case GL_OPTION_WIDTH:
                obj->width = value;
                printf("Set width of object %d to %d\n", current_bound_object, value);
                break;
            case GL_OPTION_HEIGHT:
                obj->height = value;
                printf("Set height of object %d to %d\n", current_bound_object, value);
                break;
            default:
                printf("Unknown option: %d\n", option);
        }
    } else {
        printf("Error: No object bound or invalid target\n");
    }
}

// Helper function to print object info
void printObject(unsigned int id) {
    if (id > 0 && id < MAX_OBJECTS && objects[id].active) {
        WindowObject* obj = &objects[id];
        printf("Object %d: %s (%dx%d)\n", id, obj->name, obj->width, obj->height);
    }
}

// Delete an object
void glDeleteObject(int count, unsigned int* ids) {
    for (int i = 0; i < count; i++) {
        if (ids[i] < MAX_OBJECTS && objects[ids[i]].active) {
            objects[ids[i]].active = 0;  // Mark as deleted
            printf("Deleted object ID: %d\n", ids[i]);
            
            // Unbind if this was the currently bound object
            if (current_bound_object == ids[i]) {
                current_bound_object = 0;
            }
        }
    }
}

int main() {
    printf("=== OpenGL-Style Object Management Demo ===\n\n");
    
    // Create some objects (like your example)
    unsigned int objectId = 0;
    glGenObject(1, &objectId);
    
    // Bind object to context
    glBindObject(GL_WINDOW_TARGET, objectId);
    
    // Set options of currently bound object
    glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_WIDTH, 800);
    glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_HEIGHT, 600);
    
    // Check the object
    printf("\nObject after modification:\n");
    printObject(objectId);
    
    // Unbind (set back to default)
    glBindObject(GL_WINDOW_TARGET, 0);
    
    // Try to modify when nothing is bound (should fail)
    printf("\nTrying to modify when no object is bound:\n");
    glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_WIDTH, 1024);
    
    // Create another object
    unsigned int objectId2 = 0;
    glGenObject(1, &objectId2);
    glBindObject(GL_WINDOW_TARGET, objectId2);
    glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_WIDTH, 1920);
    glSetObjectOption(GL_WINDOW_TARGET, GL_OPTION_HEIGHT, 1080);
    
    printf("\nBoth objects:\n");
    printObject(objectId);
    printObject(objectId2);
    
    // Cleanup
    glDeleteObject(1, &objectId);
    glDeleteObject(1, &objectId2);
    
    return 0;
}
