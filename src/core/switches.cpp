#include "switches.h"
#include "util.h"
#include "physics.h"

// Door lock mechanics, lifts, and cabinet verification without structures

bool canUseLift2(int fromF, int toF, bool lift2Operational, int emergencyTripsLeft){
    bool valid = false;
    bool fromValid = (fromF == 2 || fromF == 4 || fromF == 5);
    bool toValid = (toF == 2 || toF == 4 || toF == 5);

    if (fromValid && toValid && fromF != toF){
        if (lift2Operational || emergencyTripsLeft > 0){
            valid = true;}}
    return valid;}

bool canUseLift1(int fromF, int toF){
    bool valid = false;
    if ((fromF == 1 && toF == 2) || (fromF == 2 && toF == 1)){
        valid = true;}
    return valid;}

bool verifyCabinetCode(const char* code, const bool objectives[NUM_OBJECTIVES]){
    bool valid = false;
    if (objectives[OBJ_CLUE_4] && objectives[OBJ_CLUE_2] && objectives[OBJ_CLUE_7]){
        if (stringEquals(code, "427")){
            valid = true;}}
    return valid;}

bool unlockFloor3Door(const char inventory[MAX_INVENTORY_CAPACITY], int count){
    bool valid = false;
    if (hasItem(inventory, count, ENT_MASTER_KEY)){
        valid = true;}
    return valid;}
    
bool installFuseControlPanel(char inventory[MAX_INVENTORY_CAPACITY], int& count, bool objectives[NUM_OBJECTIVES], int& score){
    bool valid = false;
    if (objectives[OBJ_FUSE_INSTALLED] == false){
        if (removeItem(inventory, count, ENT_FUSE)){
            objectives[OBJ_FUSE_INSTALLED] = true;
            objectives[OBJ_LIFT2_ACTIVE] = true;
            applyScoreDelta(score, SCORE_INSTALL_FUSE);
            valid = true;}}
    return valid;
}





