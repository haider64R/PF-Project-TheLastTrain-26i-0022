#include "physics.h"
#include "util.h"


// Movement validation and resource adjustments without structures
bool hasItem(const char inventory[MAX_INVENTORY_CAPACITY],int count , char symbol){
    bool has = false;
    for (int i=0 ; i<count;i++){
        if(inventory[i]==symbol){
            has = true;
            break;}}
    return has;
}

bool addItem(char inventory[MAX_INVENTORY_CAPACITY], int & count , char symbol){
    bool possible = true;
    if (count >= MAX_INVENTORY_CAPACITY) {
        possible=  false;}
    if (possible==false) return possible;
    inventory[count]=symbol;
    count++;
    return possible;

}

bool removeItem(char inventory[MAX_INVENTORY_CAPACITY], int& count, char symbol) {
    bool found = false;
    int position = 0;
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
        inventory[count] = '\0';
    }
    if(found) return true;
    else return false;
}

void applyResourceDelta(int& energy, int& time, int newenergy, int newtime) {
    energy = clampInt(energy + newenergy, 0, MAX_ENERGY);
    time = clampInt(time + newtime, 0, MAX_TIME);
}

void applyScoreDelta(int& score, int newscore) {
    score += newscore;
}

bool isDirectlyConnected( int fromF, int fromR, int toF, int toR,
    const char horizontalConn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char& outConnType);