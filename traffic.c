#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>   // For sleep() on Linux/Mac. Use Sleep() on Windows.

// Maximum number of signals
#define MAX 3

// Structure to store traffic light info
struct TrafficLight {
    char name[10];
    int duration;
};

// Function to display all signals
void displayAll(struct TrafficLight lights[], int current) {
    printf("\n----------------------------------------\n");
    printf(" TRAFFIC LIGHT SIMULATION STATUS \n");
    printf("----------------------------------------\n");

    for (int i = 0; i < MAX; i++) {
        if (i == current)
            printf("-> %s : ACTIVE (%d sec)\n", lights[i].name, lights[i].duration);
        else
            printf("   %s : INACTIVE\n", lights[i].name);
    }

    printf("----------------------------------------\n");
}

// Count down timer for each signal
void runTimer(int seconds) {
    for (int i = seconds; i > 0; i--) {
        printf(" Time Left: %d sec\r", i);
        fflush(stdout);
        sleep(1);  
    }
    printf("\n");
}

// Initialize traffic signals with names and durations
void initLights(struct TrafficLight lights[]) {
    // Names
    char tempNames[MAX][10] = {"RED", "YELLOW", "GREEN"};

    // Durations (in seconds)
    int tempDur[MAX] = {7, 2, 5};

    for (int i = 0; i < MAX; i++) {
        // Copy names
        int j = 0;
        while (tempNames[i][j] != '\0') {
            lights[i].name[j] = tempNames[i][j];
            j++;
        }
        lights[i].name[j] = '\0';

        // Copy durations
        lights[i].duration = tempDur[i];
    }
}

// Main simulation loop
void startSimulation(struct TrafficLight lights[]) {
    int i = 0;

    while (1) {
        printf("\n========================================\n");
        printf(" CURRENT SIGNAL: %s\n", lights[i].name);
        printf("========================================\n");

        displayAll(lights, i);
        runTimer(lights[i].duration);

        i = (i + 1) % MAX; // Move to next signal
    }
}

int main() {
    struct TrafficLight lights[MAX];

    printf("========================================\n");
    printf("   TRAFFIC LIGHT SIMULATION USING ARRAY \n");
    printf("========================================\n");

    initLights(lights);

    printf("\nTraffic lights initialized successfully.\n");
    printf("RED = Stop | YELLOW = Wait | GREEN = Go\n");

    printf("\nStarting Simulation...\n");
    sleep(2);

    startSimulation(lights);

    return 0;
}
