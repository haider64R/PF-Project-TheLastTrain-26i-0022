#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include "level.h"
#include <fstream>
#include <iomanip>
using namespace std;

const char* const roomnames[NUM_FLOORS][ROOMS_PER_FLOOR] = {
    {"Entrance Lobby", "Reception", "Waiting Area", "Utility Room"},
    {"Lounge", "Archive", "Lab", "Meeting Room"},
    {"Stairwell Annex", "Security Vestibule", "Animal Room", "Control Room"},
    {"First Aid Station", "Medical Room", "Maintenance Corridor", "Office"},
    {"Security Room", "Train Boarding Platform", "Storage Room", "Observation Deck"}};

// Terminal UI and dashboard rendering using primitive parameters
void renderObjectivesChecklist(const bool objectives[NUM_OBJECTIVES]){
    printHeader("OBJECTIVES");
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
        "Mission Failed"
    };
    for(int i=0; i<NUM_OBJECTIVES; i++){
        if(objectives[i]){
            if(i==OBJ_MISSION_FAILED) cout<<COLOR_RED;
            else cout<<COLOR_GREEN;
            cout<<"[✓]";}
        else{
            cout<<COLOR_YELLOW<<"[ ]";}
        cout<<' '<<names[i]<<COLOR_CYAN<<endl;}
}

void renderRoomDetails(int floor, int room, const char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycount){
    if(floor<1 || floor>NUM_FLOORS || room<1 || room>ROOMS_PER_FLOOR || entitycount<0 || entitycount>MAX_ENTITIES_PER_ROOM){
        cout<<COLOR_RED<<"Invalid room details."<<COLOR_CYAN<<endl;
        return;}
    printHeader("ROOM INSPECTION");
    cout << "  Location   F" << floor << "-R" << room
         << " - " << roomnames[floor - 1][room - 1] << '\n';
    if (entitycount == 0) {
        cout << "  Room is empty.\n";
        return;
    }

    cout << "  Contents\n";
    for (int i = 0; i < entitycount; i++) {
        char symbol = roomentities[floor - 1][room - 1][i];
        cout << "    " << COLOR_YELLOW << symbol << COLOR_CYAN
             << "  " << getEntityName(symbol) << '\n';
    }
}

void renderDashboard(int playerfloor, int playerroom, int energy, int time, int score, const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount, int trips){
    cout << '\n';
    printBand("FIELD STATUS", COLOR_BAND_TITLE);
    cout<<COLOR_CYAN<<"Location   F"<<playerfloor<<"-R"<<playerroom;
    if(playerfloor>=1 && playerfloor<=NUM_FLOORS && playerroom>=1 && playerroom<=ROOMS_PER_FLOOR){
        cout<<" - "<<roomnames[playerfloor-1][playerroom-1];}
    cout<<COLOR_CYAN<<endl<<endl;
    int energyblocks = clampInt(energy, 0, MAX_ENERGY)*10/MAX_ENERGY;
    int timeblocks = clampInt(time, 0, MAX_TIME)*10/MAX_TIME;
    // Colours follow the same low-resource thresholds as the warnings below.
    if(energy<=20) cout<<COLOR_RED;
    else if(energy<=MAX_ENERGY/2) cout<<COLOR_YELLOW;
    else cout<<COLOR_GREEN;
    cout<<"Energy     [";
    for(int i=0; i<10; i++){
        if(i<energyblocks){
            cout<<'#';}
        else{
            cout<<'.';}}
    cout<<"] "<<setw(3)<<energy<<" / "<<MAX_ENERGY<<COLOR_CYAN<<endl;
    if(time<=10) cout<<COLOR_RED;
    else if(time<=MAX_TIME/2) cout<<COLOR_YELLOW;
    else cout<<COLOR_GREEN;
    cout<<"Time       [";
    for(int i=0; i<10; i++){
        if(i<timeblocks){
            cout<<'#';}
        else{
            cout<<'.';}}
    cout<<"] "<<setw(3)<<time<<" / "<<MAX_TIME<<COLOR_CYAN<<endl;
    cout<<COLOR_GREEN<<"Score      "<<score<<" / 520"<<COLOR_CYAN<<endl;
    cout<<"Lift Trips "<<trips<<endl;
    cout<<"Inventory  ";
    if(inventorycount==0) cout<<"Empty"<<endl;
    else{
        for(int i=0; i<inventorycount; i++){
            if(i>0){
                cout<<", ";}
            cout<<getEntityName(inventory[i]);}
        cout<<endl;}
    if(energy>0 && energy<=20){
        cout<<COLOR_YELLOW<<"LOW ENERGY :(  find energy pack or emergency kit "<<COLOR_CYAN<<endl;}
    if(time>0 && time<=10){
        cout<<COLOR_YELLOW<<"! LOW TIME :( focus on completing main objectives quickly "<<COLOR_CYAN<<endl;}
}
void renderAsciiBuilding(int playerfloor, int playerroom, const char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], const int entitycounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    ifstream file("data/building.txt");
    if(file.is_open()==false){
        cout<<COLOR_RED<<"Could not open building map."<<COLOR_CYAN<<endl;
        return;}
    char line[MAX_LINE_LEN];
    int entityfloor = -1;
    while(file.getline(line, MAX_LINE_LEN)){
        if(line[0]=='\0') break;
        int length = 0;
        while(line[length]!='\0'){
            length++;}
        // The row after a floor header contains its four rooms' entities.
        if(entityfloor!=-1){
            if(length<57){
                cout<<COLOR_RED<<"Invalid building map row."<<COLOR_CYAN<<endl;
                return;}
            for(int r=0; r<ROOMS_PER_FLOOR; r++){
                int start = 9+r*12;
                // Keep the borders and replace only the room interior.
                for(int i=start; i<start+11; i++){
                    line[i] = ' ';}
                int count = clampInt(entitycounts[entityfloor][r], 0, MAX_ENTITIES_PER_ROOM);
                for(int i=0; i<count; i++){
                    line[start+1+i*2] = roomentities[entityfloor][r][i];}
            }
            entityfloor = -1;
        }
        int highlight = -1;
        if(length>=57 && line[10]=='F' && line[12]=='-' && line[13]=='R'){
            int floor = line[11]-'0';
            if(floor>=1 && floor<=NUM_FLOORS){
                entityfloor = floor-1;}
            if(floor==playerfloor && playerroom>=1 && playerroom<=ROOMS_PER_FLOOR){
                int position = 10+(playerroom-1)*12;
                highlight = position-1;
                line[position-1] = '>';
                line[position+5] = '<';}}
        if(highlight>=0){
            for(int i=0; i<length; i++){
                if(i==highlight) cout<<COLOR_GREEN;
                cout<<line[i];
                if(i==highlight+6) cout<<COLOR_CYAN;
            }
            cout<<COLOR_CYAN<<endl;
        }
        else cout<<line<<endl;}
}
