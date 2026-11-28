#include "logger.h"
#include "util.h"
#include "level.h"
#include <fstream>
using namespace std;
// File persistence for savegame.txt and game_summary.txt using primitive variables

bool loadGameStateFromFile(const char* filename, int& playerfloor, int& playerroom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objectives[NUM_OBJECTIVES], int& trips, char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    ifstream file(filename);
    if(file.is_open()==false) return false;
    int floor, room, newenergy, newtime, newscore, newtrips, count;
    file>>floor>>room>>newenergy>>newtime>>newscore>>newtrips>>count;
    if(!file) return false;
    if(floor<1 || floor>NUM_FLOORS || room<1 || room>ROOMS_PER_FLOOR) return false;
    if(newenergy<0 || newenergy>MAX_ENERGY || newtime<0 || newtime>MAX_TIME) return false;
    if(newscore<0 || newscore>520 || newtrips<0 || newtrips>3) return false;
    if(count<0 || count>MAX_INVENTORY_CAPACITY) return false;
    char newinventory[MAX_INVENTORY_CAPACITY];
    bool newobjectives[NUM_OBJECTIVES];
    char newentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int newcounts[NUM_FLOORS][ROOMS_PER_FLOOR];
    for(int i=0; i<MAX_INVENTORY_CAPACITY; i++){
        newinventory[i] = ENT_NONE;}
    for(int i=0; i<count; i++){
        if(!(file>>newinventory[i])) return false;
        if(stringEquals(getEntityName(newinventory[i]), "Unknown")) return false;}
    for(int i=0; i<NUM_OBJECTIVES; i++){
        if(!(file>>newobjectives[i])) return false;}
    for(int f=0; f<NUM_FLOORS; f++){
        for(int r=0; r<ROOMS_PER_FLOOR; r++){
            for(int i=0; i<MAX_ENTITIES_PER_ROOM; i++){
                newentities[f][r][i] = ENT_NONE;}
            if(!(file>>newcounts[f][r])) return false;
            if(newcounts[f][r]<0 || newcounts[f][r]>MAX_ENTITIES_PER_ROOM) return false;
            for(int i=0; i<newcounts[f][r]; i++){
                if(!(file>>newentities[f][r][i])) return false;
                if(stringEquals(getEntityName(newentities[f][r][i]), "Unknown")) return false;
            }
        }
    }
    if(newobjectives[OBJ_MISSION_WON] && (newobjectives[OBJ_MISSION_FAILED] || newenergy==0 || newtime==0)) return false;
    // Apply the snapshot only after every saved value has been read successfully.
    playerfloor = floor;
    playerroom = room;
    energy = newenergy;
    time = newtime;
    score = newscore;
    trips = newtrips;
    inventorycount = count;
    for(int i=0; i<MAX_INVENTORY_CAPACITY; i++){
        inventory[i] = newinventory[i];}
    for(int i=0; i<NUM_OBJECTIVES; i++){
        objectives[i] = newobjectives[i];}
    for(int f=0; f<NUM_FLOORS; f++){
        for(int r=0; r<ROOMS_PER_FLOOR; r++){
            entitycounts[f][r] = newcounts[f][r];
            for(int i=0; i<MAX_ENTITIES_PER_ROOM; i++){
                roomentities[f][r][i] = newentities[f][r][i];
            }
        }
    }
    return true;
}

bool saveGameStateToFile(const char* filename, int playerfloor, int playerroom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount, const bool objectives[NUM_OBJECTIVES], int trips, const char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entitycounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    if(playerfloor<1 || playerfloor>NUM_FLOORS || playerroom<1 || playerroom>ROOMS_PER_FLOOR) return false;
    if(energy<0 || energy>MAX_ENERGY || time<0 || time>MAX_TIME || score<0 || score>520) return false;
    if(trips<0 || trips>3 || inventorycount<0 || inventorycount>MAX_INVENTORY_CAPACITY) return false;
    for(int f=0; f<NUM_FLOORS; f++){
        for(int r=0; r<ROOMS_PER_FLOOR; r++){
            if(entitycounts[f][r]<0 || entitycounts[f][r]>MAX_ENTITIES_PER_ROOM) return false;
        }
    }
    bool valid = false;
    ofstream file(filename);
    if(file.is_open()==false) return valid;
    file<<playerfloor<<" "<<playerroom<<endl;
    file<<energy<<" "<<time<<" "<<score<<endl;
    file<<trips<<" "<<inventorycount<<endl;
    for(int i=0; i<inventorycount; i++){
        file<<inventory[i]<<" ";}
    file<<endl;
    for(int i=0; i<NUM_OBJECTIVES; i++){
        file<<objectives[i]<<" ";}
    file<<endl;
    for(int f=0; f<NUM_FLOORS; f++){
        for(int r=0; r<ROOMS_PER_FLOOR; r++){
            file<<entitycounts[f][r];
            for(int i=0; i<entitycounts[f][r]; i++){
                file<<" "<<roomentities[f][r][i];}
            file<<endl;}}
    file.close();
    if(file.fail()==false){
        valid = true;}
    return valid;
}

void writeGameSummaryReport(const char* filename, int score, int energy, int time, const bool objectives[NUM_OBJECTIVES], bool victory){
    ofstream file(filename);
    if(file.is_open()==false) return;
    file<<"THE LAST TRAIN *-GAME SUMMARY-* "<<endl;
    if(victory){
        file<<"Result: Victory!! :) "<<endl;}
    else if(objectives[OBJ_MISSION_FAILED] || energy<=0 || time<=0){
        file<<"Result: Defeat"<<endl;}
    else{
        file<<"Result: Session Ended - Mission Incomplete"<<endl;}
    file<<"Score: "<<score<<endl;
    file<<"Remaining Energy: "<<energy<<endl;
    file<<"Remaining Time: "<<time<<endl;
    file<<endl<<"Objectives:"<<endl;
    const char* names[NUM_OBJECTIVES] = {
        "Collect Master Key",
        "Find Clue 4",
        "Find Clue 2",
        "Find Clue 7",
        "Unlock Cabinet",
        "Collect Train Key",
        "Collect Fuse",
        "Install Fuse",
        "Collect Lift Pass",
        "Activate Lift 2",
        "Rescue Passenger",
        "Collect Cat Carrier",
        "Secure Cat",
        "Prepare Train",
        "Win Mission",
        "Mission Failed"};
    for(int i=0; i<NUM_OBJECTIVES; i++){
        file<<names[i]<<": ";
        if(objectives[i]){
            file<<"Yes"<<endl;}
        else{
            file<<"No"<<endl;}}
    file.close();
}
