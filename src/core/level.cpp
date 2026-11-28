#include "level.h"
#include "util.h"
#include <fstream>
#include <iostream>
using namespace std;
// Modular implementation using primitive arrays for map parsing and verification

bool validateStartingRoom(int fromF, int fromR, const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1]){
    bool valid = false;
    if (fromF < 1 || fromF > NUM_FLOORS || fromR < 1 || fromR > ROOMS_PER_FLOOR)
        return valid;
    if (fromR > 1){
        char connection = horizontalconn[fromF - 1][fromR - 2];
        if (connection == CONN_DOOR || connection == CONN_WINDOW){
            valid = true;}}
    if (fromR < ROOMS_PER_FLOOR){
        char connection = horizontalconn[fromF - 1][fromR - 1];
        if (connection == CONN_DOOR || connection == CONN_WINDOW){
            valid = true;}}
    if (fromR == 1){
        valid = true;}
    if ((fromF == 1 || fromF == 2) && (fromR == 2 || fromR == 3)){
        valid = true;}
    
    return valid;
}

const char* getEntityName(char symbol){
    const char* name = "Unknown";
    if (symbol == ENT_EMERGENCY_CARD){
        name = "Emergency Access Card";}
    else if (symbol == ENT_CAT){
        name = "Cat";}
    else if (symbol == ENT_ENERGY_PACK){
        name = "Energy Pack";}
    else if (symbol == ENT_CLUE_7){
        name = "Clue Digit 7";}
    else if (symbol == ENT_CONTROL_PANEL){
        name = "Control Panel";}
    else if (symbol == ENT_MEDICAL_KIT){
        name = "Medical Kit";}
    else if (symbol == ENT_MASTER_KEY){
        name = "Master Key";}
    else if (symbol == ENT_OBSERVATION_TOKEN){
        name = "Observation Token";}
    else if (symbol == ENT_CABINET_TRAIN_KEY){
        name = "Cabinet or Train Key";}
    else if (symbol == ENT_FUSE){
        name = "Fuse";}
    else if (symbol == ENT_PASSENGER){
        name = "Passenger";}
    else if (symbol == ENT_CLUE_2){
        name = "Clue Digit 2";}
    else if (symbol == ENT_CAT_CARRIER){
        name = "Cat Carrier";}
    else if (symbol == ENT_LIFT_PASS){
        name = "Lift Pass";}
    else if (symbol == ENT_EMERGENCY_TOOLKIT){
        name = "Emergency Toolkit";}
    else if (symbol == ENT_CLUE_4){
        name = "Clue Digit 4";}
    else if (symbol == ENT_NONE){
        name = "Empty";}
    return name;
}


bool loadBuildingMap(const char* filename, char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    // Labels start at column 10; each room occupies 12 columns.
    bool found[NUM_FLOORS] = {false};
    for(int f=0; f<NUM_FLOORS; f++){
        for(int r=0; r<ROOMS_PER_FLOOR-1; r++){
            horizontalconn[f][r] = CONN_NONE;}
        for(int r=0; r<ROOMS_PER_FLOOR; r++){
            entitycounts[f][r] = 0;
            for(int i=0; i<MAX_ENTITIES_PER_ROOM; i++){
                roomentities[f][r][i] = ENT_NONE;
            }
        }
    }
    ifstream file(filename);
    if(file.is_open()==false) return false;
    char line[MAX_LINE_LEN];
    char objects[MAX_LINE_LEN];
    while(file.getline(line, MAX_LINE_LEN)){
        int length = 0;
        while(line[length]!='\0'){
            length++;}
        if(length>=57 && line[10]=='F' && line[12]=='-' && line[13]=='R' && line[14]=='1'){
            int floor = line[11]-'0';
            if(floor<1 || floor>NUM_FLOORS) return false;
            if(found[floor-1]) return false;
            for(int r=0; r<ROOMS_PER_FLOOR-1; r++){
                int start = 15+r*12;
                int end = 22+r*12;
                char connection = CONN_NONE;
                for (int i = start; i < end; i++) {
                    char symbol = line[i];
                    if (symbol == ' ' || symbol == '\t') continue;
                    if (connection != CONN_NONE) return false;

                    if (symbol == CONN_LOCKED_DOOR && i + 1 < end && line[i + 1] == '1') {
                        connection = conn_LIFT1;
                        i++;
                    } else if (symbol == CONN_DOOR || symbol == CONN_WINDOW ||
                               symbol == CONN_LOCKED_DOOR || symbol == CONN_SOLID_WALL) {
                        connection = symbol;
                    } else {
                        return false;
                    }
                }
                horizontalconn[floor-1][r] = connection;
            }
            if(!file.getline(objects, MAX_LINE_LEN)) return false;
            int objectlength = 0;
            while(objects[objectlength]!='\0'){
                objectlength++;}
            if(objectlength<57) return false;
            for(int r=0; r<ROOMS_PER_FLOOR; r++){
                int start = 9+r*12;
                int end = 20+r*12;
                for(int i=start; i<end; i++){
                    if(objects[i]==' ' || objects[i]=='\t') continue;
                    if(stringEquals(getEntityName(objects[i]), "Unknown")) return false;
                    int count = entitycounts[floor-1][r];
                    if(count>=MAX_ENTITIES_PER_ROOM) return false;
                    roomentities[floor-1][r][count] = objects[i];
                    entitycounts[floor-1][r]++;}}
            found[floor-1] = true;}}
    if(file.bad() || (file.fail() && file.eof()==false)) return false;
    for(int f=0; f<NUM_FLOORS; f++){
        if(found[f]==false) return false;}
    return true;


}

bool loadInitialState(
    const char* filename, int& playerfloor, int& playerroom,
    int& energy, int& time, int& score,
    char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount,
    bool objectives[NUM_OBJECTIVES], int& trips
) {
    ifstream file(filename);
    if (!file) return false;

    const int limits[3] = {MAX_ENERGY, MAX_TIME, 520};
    int values[3] = {};
    bool found[3] = {};
    char line[MAX_LINE_LEN];

    while (file.getline(line, MAX_LINE_LEN)) {
        int colon = 0;
        while (line[colon] != ':' && line[colon] != '\0') {
            colon++;
        }
        if (line[colon] == '\0') continue;

        line[colon] = '\0';
        char* value = &line[colon + 1];
        trimWhitespace(line);

        int index;
        if (stringEquals(line, "INITIAL_ENERGY")) index = 0;
        else if (stringEquals(line, "INITIAL_TIME")) index = 1;
        else if (stringEquals(line, "INITIAL_SCORE")) index = 2;
        else continue;

        trimWhitespace(value);
        if (found[index] || value[0] == '\0') return false;

        int number = 0;
        for (int i = 0; value[i] != '\0'; i++) {
            if (value[i] < '0' || value[i] > '9') return false;
            number = number * 10 + (value[i] - '0');
            if (number > limits[index]) return false;
        }

        values[index] = number;
        found[index] = true;
    }

    if (file.bad() || (file.fail() && !file.eof())) return false;
    if (!found[0] || !found[1] || !found[2]) return false;

    energy = values[0];
    time = values[1];
    score = values[2];
    playerfloor = playerroom = trips = inventorycount = 0;

    for (int i = 0; i < MAX_INVENTORY_CAPACITY; i++) {
        inventory[i] = ENT_NONE;
    }
    for (int i = 0; i < NUM_OBJECTIVES; i++) {
        objectives[i] = false;
    }

    return true;
}
