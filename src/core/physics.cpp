#include "physics.h"
#include "util.h"


// Movement validation and resource adjustments without structures

void applyScoreDelta(int& score, int newscore) {
    score += newscore;
}

bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY],int count , char symbol){
    bool has = false;
    if(count<0 || count>MAX_INVENTORY_CAPACITY) return false;
    for (int i=0 ; i<count;i++){
        if(inventory[i]==symbol){
            has = true;
            break;}}
    return has;
}

void applyResourceDelta(int& energy, int& time, int newenergy, int newtime) {
    energy = clampInt(energy + newenergy, 0, MAX_ENERGY);
    time = clampInt(time + newtime, 0, MAX_TIME);
}


bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int & count , char symbol){
    bool possible = true;
    if (count< 0 || count >= MAX_INVENTORY_CAPACITY) {
        possible=  false;}
    if (possible==false) return possible;
    inventory[count]=symbol;
    count++;
    return possible;

}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& count, char symbol) {
    bool found = false;
    int position = 0;
    if(count<=0 || count>MAX_INVENTORY_CAPACITY) return false;
    for (int i = 0; i < count; i++) {
        if (inventory[i] == symbol) {
            found = true;
            position = i;
            break;}}
    if (found) {
        for (int i = position; i < count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }
        count--;
        inventory[count] = ENT_NONE;
    }
    if(found) return true;
    else return false;
}


bool isDirectlyConnected( int fromF, int fromR, int toF, int toR, const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& contype){
    contype = CONN_NONE;
    bool valid = true;
    if (fromF < 1 || fromF > NUM_FLOORS || toF < 1 || toF > NUM_FLOORS || fromR < 1 || fromR > ROOMS_PER_FLOOR || toR < 1 || toR > ROOMS_PER_FLOOR) 
        valid = false;
    if (valid==false) return valid;

    if(fromF==toF && (fromR ==  1 + toR  || toR ==  1+fromR)){
        int smallerroom;
        if(fromR<toR) smallerroom= fromR;
        else smallerroom = toR;
        char connection = horizontalConn[toF - 1][smallerroom - 1];
        if (connection == CONN_DOOR || connection == CONN_WINDOW ||connection == CONN_LOCKED_DOOR) {
            contype = connection;
            return valid;}}

    if (fromR == 1 && toR == 1 && ( toF == 1+fromF || fromF == 1+toF)) {
        int smallerfloor;
        if (fromF < toF) smallerfloor = fromF;
        else smallerfloor = toF;
        if (smallerfloor == 1 || smallerfloor == 2 || smallerfloor == 4) {
            contype = conn_STAIR;
            return valid;
        }
    }
    if (toR == 4 && fromR == 4 && toF != fromF) {
        bool fromValid = (fromF == 2 || fromF == 4 || fromF == 5);
        bool toValid = (toF == 2 || toF == 4 || toF == 5);

        if (toValid && fromValid ) {
            contype = conn_LIFT2;
            return valid;
        }
    }
    if ((toF == 2 && fromF  == 1) || (toF== 1 && fromF == 2)) {

        bool fromValid = (fromR == 2 || fromR == 3);
        bool toValid = (toR == 2 || toR == 3);

        if (fromValid && toValid) {
            contype = conn_LIFT1;
            return valid;
        }
    }
    return false;
}

bool canTraverse(int toF, int toR, char contype, const char inventory[MAX_INVENTORY_CAPACITY], int count, int emergencyTripsLeft, bool lift2Operational){
    bool valid = false;
    if ( toF > NUM_FLOORS || toF < 1 || toR < 1 || toR > ROOMS_PER_FLOOR)
        return valid;
    if (contype == CONN_DOOR || contype == CONN_WINDOW || contype == conn_STAIR || contype == conn_LIFT1){
        valid = true;}
    else if (contype == CONN_LOCKED_DOOR){
        valid = hasItem(inventory, count, ENT_MASTER_KEY);}
    else if (contype == conn_LIFT2){
        if (lift2Operational){
            valid = hasItem(inventory, count, ENT_LIFT_PASS);}
        else{
            valid = hasItem(inventory, count, ENT_EMERGENCY_CARD) && emergencyTripsLeft > 0;}
        }
    return valid;
}