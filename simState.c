#include <stdio.h> 
#include <stdlib.h>
#include <string.h>


#define MAX_STATES 8  // Maximum number of states in the state machine (A-H)


// Define a structure to represent a state in the state machine
typedef struct {
   char name;         // Name of the state (e.g., 'A', 'B', etc.)
   char next_state_0; // Next state when input is '0'
   char next_state_1; // Next state when input is '1'
   int deleted;       // Flag to indicate if the state is deleted (1 = deleted, 0 = not deleted)
} State;


State states[MAX_STATES]; // Array to store all states in the state machine
char current_state;       // Variable to store the current state


// Function to initialize the state machine with predefined transitions
void initializeStates() {
   // Initialize each state with its name, transitions for input '0' and '1', and set deleted flag to 0
   states[0] = (State){'A', 'G', 'D', 0};
   states[1] = (State){'B', 'E', 'G', 0};
   states[2] = (State){'C', 'A', 'B', 0};
   states[3] = (State){'D', 'C', 'H', 0};
   states[4] = (State){'E', 'D', 'C', 0};
   states[5] = (State){'F', 'B', 'E', 0};
   states[6] = (State){'G', 'H', 'A', 0};
   states[7] = (State){'H', 'H', 'F', 0};
   current_state = 'E';
}


// Function to find a state by its name
State* findState(char name) {
   // Loop through all states to find the one with the matching name
   for (int i = 0; i < MAX_STATES; i++) {
       if (states[i].name == name && !states[i].deleted) { // Check if the state matches and is not deleted
           return &states[i]; // Return a pointer to the state
       }
   }
   return NULL; // Return NULL if the state is not found or is deleted
}


// Function to process an input (0 or 1) and update the current state
void processInput(char input) {
   State *state = findState(current_state); // Find the current state
   if (state) { // If the state is found
       // Update the current state based on the input
       current_state = (input == '0') ? state->next_state_0 : state->next_state_1;
       printf("%c\n", current_state); // Print the new current state
   }
}


// Function to change the transition for the current state based on input (0 or 1)
void changeTransition(char input, char new_state) {
   State *state = findState(current_state); // Find the current state
   if (state) { // If the state is found
       if (input == '0') state->next_state_0 = new_state; // Update next state for input '0'
       else state->next_state_1 = new_state; // Update next state for input '1'
   }
}


// Function to print all non-deleted states and their transitions
void printStates() {
   // Loop through all states
   for (int i = 0; i < MAX_STATES; i++) {
       if (!states[i].deleted) { // Check if the state is not deleted
           // Print the state name and its transitions for input '0' and '1'
           printf("%c %c %c\n", states[i].name, states[i].next_state_0, states[i].next_state_1);
       }
   }
}


// Recursive function to perform Depth-First Search (DFS) and mark reachable states
void dfs(char state, int visited[]) {
   State *current = findState(state); // Find the current state
   if (!current || visited[state - 'A']) return; // If the state is not found or already visited, return


   visited[state - 'A'] = 1; // Mark the state as visited
   dfs(current->next_state_0, visited); // Recursively visit the next state for input '0'
   dfs(current->next_state_1, visited); // Recursively visit the next state for input '1'
}


// Function to identify and print unreachable (garbage) states
void identifyGarbage() {
   int visited[MAX_STATES] = {0}; // Array to track visited states (initialized to 0)
   dfs(current_state, visited); // Perform DFS starting from the current state


   int hasGarbage = 0; // Flag to check if there are any unreachable states
   printf("Garbage: ");
   for (int i = 0; i < MAX_STATES; i++) { // Loop through all states
       if (!visited[i] && !states[i].deleted) { // If the state is not visited and not deleted
           printf("%c ", states[i].name); // Print the unreachable state
           hasGarbage = 1; // Set the flag to indicate garbage exists
       }
   }


   if (!hasGarbage) { // If no garbage states were found
       printf("No Garbage");
   }
   printf("\n"); // Print a newline
}


// Function to delete a state by marking it as deleted
void deleteStateRecursive(char name) {   // Defining a function that takes a state name (character) as input
    State *state = findState(name);  // Find the state object with the given name (name is a character)

    if (!state) {   // If no state was found (state is NULL)
        printf("State %c not found or already deleted.\n", name);  // Print an error message
        return;   // Exit the function (no action taken)
    }

    state->deleted = 1;  // Mark the found state as deleted (using the 'deleted' flag in the State struct)
    printf("Deleted: %c\n", name);  // Print that the state was deleted

    // Check for states that transition to this one
    for (int i = 0; i < MAX_STATES; i++) {  // Loop through all possible states (up to MAX_STATES)
        if (!states[i].deleted) {   // If the current state is not already marked as deleted
            if (states[i].next_state_0 == name) {  // Check if the next transition for state 0 leads to the deleted state
                states[i].next_state_0 = '/';  // Invalidate this transition by setting it to '/' (assuming '/' means no valid transition)
            }
            if (states[i].next_state_1 == name) {  // Check if the next transition for state 1 leads to the deleted state
                states[i].next_state_1 = '/';  // Invalidate this transition by setting it to '/'
            }

            // If a state has both transitions invalid, delete it recursively
            if (states[i].next_state_0 == '/' && states[i].next_state_1 == '/') {  // If both transitions are invalid
                deleteStateRecursive(states[i].name);  // Recursively delete the state that now has no valid transitions
            }
        }
    }
}



// Main function to run the program
int main() {
   initializeStates(); // Initialize the state machine
   printf("%c\n", current_state); // Print the starting state


   char command[10]; // total input length + flexibility
   while (scanf("%s", command) != EOF) { // Read commands until end of input
       if (strcmp(command, "0") == 0 || strcmp(command, "1") == 0) { // If the command is '0' or '1'
           processInput(command[0]); // Process the input
       } else if (command[0] == 'c') { // If the command is 'c' (change transition)
           char input, new_state;
           scanf(" %c %c", &input, &new_state); // Read the input and new state
           changeTransition(input, new_state); // Change the transition
       } else if (command[0] == 'p') { // If the command is 'p' (print states)
           printStates(); // Print all non-deleted states
       } else if (command[0] == 'g') { // If the command is 'g' (garbage identification)
           identifyGarbage(); // Identify and print unreachable states
       } else if (command[0] == 'd') { // If the command is 'd' (delete state)
    char name;
    if (scanf(" %c", &name) == 1) {
        deleteStateRecursive(name); // Recursive deletion
    } else {
        printf("No states deleted.\n");
    }

           } else {
               printf("No states deleted.\n"); // If no state name is provided
           }
       }
   return 0; // End of program
}
