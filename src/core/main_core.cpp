#include "simulator.h"
#include "level.h"
#include "util.h"
#include "logger.h"
#include "viewer_iface.h"
#include <iostream>
using namespace std;
int main() {
    cout << COLOR_CYAN;
    // Player State Primitives
    int playerFloor = 1;
    int playerRoom = 1;
    int energy = INITIAL_ENERGY;
    int time = INITIAL_TIME;
    int score = INITIAL_SCORE;
    
    char inventory[MAX_INVENTORY_CAPACITY];
    int inventoryCount = 0;
    int emergencyTripsLeft = 0;

    // Objective State Booleans
    bool objectives[NUM_OBJECTIVES] = { false };

    // Building Connectivity & Entity Parallel Matrices
    char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
    char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};

    const char* mapFile = "data/building.txt";
    const char* initStateFile = "data/initial-state.txt";

    if (!loadBuildingMap(mapFile, horizontalConn, roomEntities, entityCounts)) {
        cout << COLOR_RED << "Error: Could not load " << mapFile << COLOR_CYAN << "\n";
        cout << COLOR_RESET;
        return 1;
    }

    if (!loadInitialState(initStateFile, playerFloor, playerRoom, energy, time, score,
                          inventory, inventoryCount, objectives, emergencyTripsLeft)) {
        cout<< COLOR_RED << "Error: Could not load " << initStateFile << COLOR_CYAN << "\n";
        cout << COLOR_RESET;
        return 1;
    }

    cout <<COLOR_HEADING<<"o---*---o---*---o---*---o---*---o---*---o---*---o"<<endl;
    cout <<COLOR_HEADING<< "       The Last Train ~ GAME STARTED        "<<endl;
    cout << "o---*---o---*---o---*---o---*---o---*---o---*---o"<<COLOR_CYAN<<endl;

    runSimulation(playerFloor, playerRoom, energy, time, score,
                  inventory, inventoryCount, objectives, emergencyTripsLeft,
                  horizontalConn, roomEntities, entityCounts);

    cout << COLOR_RESET;
    return 0;
}
