#include "level.h"
#include "util.h"
#include <fstream>
#include <iomanip>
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
                for(int i=start; i<end; i++){
                    if(line[i]==' ' || line[i]=='\t') continue;
                    if(line[i]=='L' && line[i+1]=='1'){
                        horizontalconn[floor-1][r] = conn_LIFT1;}
                    else{
                        horizontalconn[floor-1][r] = line[i];}
                    break;}}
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

bool loadInitialState(const char* filename, int& playerfloor, int& playerroom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objectives[NUM_OBJECTIVES], int& trips){
    bool valid = false;
    ifstream file(filename);
    if(file.is_open()==false) return valid;
    playerfloor = 0;
    playerroom = 0;
    energy = INITIAL_ENERGY;
    time = INITIAL_TIME;
    score = INITIAL_SCORE;
    trips = 0;
    inventorycount = 0;
    for(int i=0; i<MAX_INVENTORY_CAPACITY; i++){
        inventory[i] = ENT_NONE;}
    for(int i=0; i<NUM_OBJECTIVES; i++){
        objectives[i] = false;}
    bool energyfound = false, timefound = false, scorefound = false;
    char key[MAX_LINE_LEN];
    char line[MAX_LINE_LEN];
    while(file >> setw(MAX_LINE_LEN) >> key){
        int keylength = 0;
        while(key[keylength]!='\0'){
            keylength++;}
        if(keylength==MAX_LINE_LEN-1) return valid;
        if(stringEquals(key, "INITIAL_ENERGY:")){
            if(!(file >> energy)) return valid;
            energyfound = true;}
        else if(stringEquals(key, "INITIAL_TIME:")){
            if(!(file >> time)) return valid;
            timefound = true;}
        else if(stringEquals(key, "INITIAL_SCORE:")){
            if(!(file >> score)) return valid;
            scorefound = true;}
        file.getline(line, MAX_LINE_LEN);}
    if(file.bad() || (file.fail() && file.eof()==false)) return valid;
    if(energyfound==false || timefound==false || scorefound==false) return valid;
    if(energy<0 || energy>MAX_ENERGY || time<0 || time>MAX_TIME || score<0 || score>520) return valid;
    valid = true;
    return valid;
}
