#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXPLACEMENTS 10

// create struct to hold all locations + info in a 2D array

typedef struct Placement Placement;

struct Placement{
    int identifier;
    long long int currentFoodLevel;
    long long int previousFoodLevel;
    long long int foodTaken;
};

typedef struct Location Location;

struct Location{
    char name[20];
    int numPlacements;
    long long int locationSum;
    // placements is a "substruct" to create a new placement struct for every new idInput called within a location
    Placement *placements;
};

// initializing the Location structure for a new location
void initLocation(Location *location, const char *name) {
    strncpy(location->name, name, 20); // name of location
    location->placements = NULL; // initialized to null to let it dynamically allocate later
    location->numPlacements = 0; // initializes to 0, tracks # of placements within each location
    location->locationSum = 0; // initializes to 0, tracks sum of food taken for location
}

int main() {

    // define array + vars, malloc for locationArray
    char name[20];
    int idInput;
    long long int foodLevelInput;
    int maxLocations = 10;
    int numLocations = 0;
    printf(" \n");
    Location *locationArray = (Location*)(malloc(sizeof(Location) * 10));
    for(int i = 0; i < maxLocations; i++){
        if(locationArray[i].placements == NULL){
            locationArray[i].placements = malloc(sizeof(Placement) * MAXPLACEMENTS);
            for(int j = 0; j < MAXPLACEMENTS; j++){
                locationArray[i].placements[j].identifier = 0;
                locationArray[i].placements[j].currentFoodLevel = 0;
                locationArray[i].placements[j].previousFoodLevel = 0;
                locationArray[i].placements[j].foodTaken = 0;
                //printf("%lld\n", locationArray[i].placements[j].foodTaken);
            }
            
        }
    }
    
    while(1) {

        // get input
        scanf("%s", name);
        scanf("%d", &idInput);
        scanf("%lld", &foodLevelInput);

        //check for termination conditions
        if (strcmp(name, "END") == 0 && idInput == -1 && foodLevelInput == -1) {
            // printf("debug terminator 2\n");
            goto Terminator;
        }
        
        // iterates through locationsArray to find matching locations
        while(1){

            for(int i = 0; i <= numLocations; i++){
            if(locationArray[i].placements == NULL){
                locationArray[i].placements = malloc(sizeof(Placement) * MAXPLACEMENTS);
                for(int j = 0; j < MAXPLACEMENTS; j++){
                    locationArray[i].placements[j].identifier = 0;
                    locationArray[i].placements[j].currentFoodLevel = 0;
                    locationArray[i].placements[j].previousFoodLevel = 0;
                    locationArray[i].placements[j].foodTaken = 0;
                }
                
            }
        }

            for (int i = 0; i < numLocations; i++) {

                // if prev location found at index i
                if (strcmp(locationArray[i].name, name) == 0) {
                    
                    for (int j = 0; j < locationArray[i].numPlacements; j++) {

                        // if prev placement found at index j, within index i of locations
                        // else if food goes up print 0
                        
                        if(locationArray[i].placements[j].identifier == idInput){

                            if(locationArray[i].placements[j].currentFoodLevel > foodLevelInput){
                                // printf("FOOD LOST: %lld\n", locationArray[i].placements[j].currentFoodLevel - foodLevelInput);
                                // printf("FOOD TAKEN: %lld\n", locationArray[i].placements[j].foodTaken);
                                    locationArray[i].placements[j].foodTaken = 0;
                                locationArray[i].placements[j].foodTaken += (locationArray[i].placements[j].currentFoodLevel - foodLevelInput);
                                printf("%lld\n", locationArray[i].placements[j].currentFoodLevel - foodLevelInput);
                            }
                            else{
                                printf("0\n");
                            }
                            locationArray[i].placements[j].currentFoodLevel = (foodLevelInput);
                            goto placementFound;

                        }
                                            
                    }

                    // placement not found, new placement made
                    locationArray[i].placements[locationArray[i].numPlacements].identifier = idInput;
                    locationArray[i].placements[locationArray[i].numPlacements].currentFoodLevel = foodLevelInput;
                    locationArray[i].numPlacements++;
                    printf("New placement.\n");
                    goto placementFound;

                }

            }
                
            // location not found, add new location w/ placement ID
            initLocation(&locationArray[numLocations], name);
            locationArray[numLocations].placements = malloc(sizeof(Placement) * MAXPLACEMENTS);
            locationArray[numLocations].placements[locationArray[numLocations].numPlacements].identifier = idInput;
            // printf("foodLevelInput in initLocation: %lld\n", foodLevelInput);
            // printf("currentFoodLevel in initLocation: %lld\n", locationArray[numLocations].placements[locationArray[numLocations].numPlacements].currentFoodLevel);
            locationArray[numLocations].placements[locationArray[numLocations].numPlacements].currentFoodLevel = foodLevelInput;
            // printf("currentFoodLevel in initLocation after equals: %lld\n", locationArray[numLocations].placements[locationArray[numLocations].numPlacements].currentFoodLevel);
            locationArray[numLocations].numPlacements++;
            printf("New placement.\n");
            numLocations++;
            goto placementFound;
            
        }

        // jump/goto to break loop regardless of the outcome
        placementFound:
        // check if the array is almost full and needs to be resized
        if (numLocations >= maxLocations - 1) {
            // double the size of the array
            int newSize = maxLocations * 2;
            locationArray = realloc(locationArray, sizeof(Location) * newSize);
        }

    }

    Terminator:
    // break -> termination sequence
    for (int i = 0; i < numLocations; i++) {

        long long int totalFoodLost = 0;

        for (int j = 0; j < locationArray[i].numPlacements; j++){

            totalFoodLost += locationArray[i].placements[j].foodTaken;
            // printf("%lld\n", totalFoodLost);

        }

        printf("%s %lld\n", locationArray[i].name, totalFoodLost);

    }

    // free allocated memory before exiting the program
    for (int i = 0; i < numLocations; i++) {
        free(locationArray[i].placements);
    }
    free(locationArray);

    return 0;

}