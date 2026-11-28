#include "simulator.h"
#include "physics.h"
#include "switches.h"
#include "logger.h"
#include "viewer_iface.h"
#include "util.h"
#include <iostream>
#include <fstream>
#include "level.h"
using namespace std;
// Modular simulation loop using primitive variables

void showhelp(){
    printHeader("SYMBOLS & HELP");
    const char symbols[] = "<)\\4*~;(!%$27^@&";
    for(int i=0; symbols[i]!='\0'; i++){
        cout<<"  "<<COLOR_YELLOW<<symbols[i]<<COLOR_CYAN<<"  "<<getEntityName(symbols[i])<<endl;}
    cout<<endl;
    cout<<COLOR_CYAN<<"D = Door   W = Window   L = Locked Door   # = Solid Wall"<<endl;
    cout<<COLOR_CYAN<<"S = Stairs   L1 = Lift 1   L2 = Lift 2"<<endl;
    cout<<"Inspect rooms to discover clues. Enter symbols when collecting or using."<<endl;
    cout<<"Medical Kit: use at F4-R1. Cat Carrier: use at F3-R3."<<endl;
    cout<<"Fuse: use at F3-R4. Train Key: use at F5-R2."<<endl;
    cout<<"Master Key, Lift Pass and Emergency Card work when carried."<<endl;
    cout<<"Energy Packs, Toolkit and Observation Token apply bonuses on collection."<<endl;
    cout<<"Save before quitting. The map shows current items and refreshes after successful actions."<<endl;
    cout<<endl;
    cout<<COLOR_CYAN<<"Move costs  \nEnergy ( door or stairs : 2 , window : 3 , lift : 4. )"<<endl;
    cout<<COLOR_CYAN<<"Time ( door or stairs : 1 , window : 2 , lift : 3 )"<<endl;
    cout<<COLOR_CYAN<<"Inspect, collect, use and unlock cost 1 for both energy and time. Viewing is free."<<endl;
}

bool handleMoveCommand(int targetfloor, int targetroom, int& currentfloor, int& currentroom, int& energy, int& time, const char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], const char inventory[MAX_INVENTORY_CAPACITY], int inventorycount, int& trips, bool lift2operational){
    bool valid = false;
    char connection = CONN_NONE;
    if(isDirectlyConnected(currentfloor, currentroom, targetfloor, targetroom, horizontalconn, connection)==false){
        if(targetfloor<1 || targetfloor>NUM_FLOORS || targetroom<1 || targetroom>ROOMS_PER_FLOOR){
            cout<<COLOR_YELLOW<<"Choose a floor from 1 to 5 and a room from 1 to 4."<<COLOR_CYAN<<endl;}
        else if(targetfloor==currentfloor && targetroom==currentroom){
            cout<<COLOR_YELLOW<<"You are already in that room."<<COLOR_CYAN<<endl;}
        else if(targetfloor==currentfloor && (targetroom==currentroom+1 || currentroom==targetroom+1)){
            cout<<COLOR_YELLOW<<"No direct passage connects these rooms."<<COLOR_CYAN<<endl;}
        else{
            cout<<COLOR_YELLOW<<"That room is not directly connected to your current room."<<COLOR_CYAN<<endl;}
        return valid;}
    if(canTraverse(targetfloor, targetroom, connection, inventory, inventorycount, trips, lift2operational)==false){
        if(connection==CONN_LOCKED_DOOR){
            cout<<COLOR_YELLOW<<"Door locked: collect the Master Key first."<<COLOR_CYAN<<endl;}
        else if(connection==conn_LIFT2){
            if(lift2operational){
                cout<<COLOR_YELLOW<<"Lift 2 requires the Lift Pass in your inventory."<<COLOR_CYAN<<endl;}
            else if(hasItem(inventory, inventorycount, ENT_EMERGENCY_CARD)==false){
                cout<<COLOR_YELLOW<<"Lift 2 is offline: install the Fuse or obtain the Emergency Access Card."<<COLOR_CYAN<<endl;}
            else{
                cout<<COLOR_YELLOW<<"No emergency lift trips remain. Repair Lift 2 and collect the Lift Pass."<<COLOR_CYAN<<endl;}}
        return valid;}
    if(energy<=0 || time<=0) return valid;
    int energychange = COST_MOVE_ORDINARY_ENERGY;
    int timechange = COST_MOVE_ORDINARY_TIME;
    if(connection==CONN_WINDOW){
        energychange = COST_MOVE_WINDOW_ENERGY;
        timechange = COST_MOVE_WINDOW_TIME;}
    else if(connection==conn_LIFT1 || connection==conn_LIFT2){
        energychange = COST_MOVE_LIFT_ENERGY;
        timechange = COST_MOVE_LIFT_TIME;}
    applyResourceDelta(energy, time, energychange, timechange);
    if(connection==conn_LIFT2 && lift2operational==false){
        trips--;}
    currentfloor = targetfloor;
    currentroom = targetroom;
    cout<<COLOR_GREEN<<"Moved to F"<<currentfloor<<"-R"<<currentroom;
    if(connection==CONN_WINDOW){
        cout<<" through a window.";}
    else if(connection==conn_STAIR){
        cout<<" using the stairs.";}
    else if(connection==conn_LIFT1){
        cout<<" using Lift 1.";}
    else if(connection==conn_LIFT2){
        cout<<" using Lift 2.";}
    else{
        cout<<" through a door.";}
    cout<<COLOR_CYAN<<endl;
    valid = true;
    return valid;
}
bool handleCollectCommand(char symbol, int currentfloor, int currentroom, int& energy, int& time, int& score, char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entitycount, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objectives[NUM_OBJECTIVES]){
    bool valid = false;
    if(entitycount<0 || entitycount>MAX_ENTITIES_PER_ROOM) return valid;
    if(currentfloor<1 || currentfloor>NUM_FLOORS || currentroom<1 || currentroom>ROOMS_PER_FLOOR)
        return valid;
    if(energy<=0 || time<=0) return valid;
    bool collectible = ( symbol==ENT_MASTER_KEY || symbol==ENT_ENERGY_PACK || symbol==ENT_EMERGENCY_TOOLKIT || symbol==ENT_FUSE || symbol==ENT_LIFT_PASS || symbol==ENT_MEDICAL_KIT || symbol==ENT_EMERGENCY_CARD || symbol==ENT_CAT_CARRIER || symbol==ENT_OBSERVATION_TOKEN || symbol==ENT_CABINET_TRAIN_KEY);
    if(collectible==false){
        cout<<COLOR_YELLOW<<"That symbol is not a collectible item. Inspect clues; use equipment for rescues."<<COLOR_CYAN<<endl;
        return valid;}
    if(symbol==ENT_CABINET_TRAIN_KEY && objectives[OBJ_CABINET_UNLOCKED]==false){
        cout<<COLOR_YELLOW<<"Unlock the cabinet before collecting the Train Key."<<COLOR_CYAN<<endl;
        return valid;}
    int position = -1;
    for(int i=0; i<entitycount; i++){
        if(roomentities[currentfloor-1][currentroom-1][i]==symbol){
            position = i;
            break;}}
    if(position==-1){
        cout<<COLOR_YELLOW<<"That item is not in this room. Choose Inspect to see its contents."<<COLOR_CYAN<<endl;
        return valid;}
    if(addItem(inventory, inventorycount, symbol)==false){
        cout<<COLOR_YELLOW<<"Your inventory is full."<<COLOR_CYAN<<endl;
        return valid;}
    for(int i=position; i<entitycount-1; i++){
        roomentities[currentfloor-1][currentroom-1][i] =
            roomentities[currentfloor-1][currentroom-1][i+1];}
    entitycount--;
    roomentities[currentfloor-1][currentroom-1][entitycount] = ENT_NONE;
    applyResourceDelta(energy, time, COST_ITEM_PICKUP_ENERGY, COST_ITEM_PICKUP_TIME);
    int objective = -1;
    int points = 0;
    if(symbol==ENT_MASTER_KEY){
        objective = OBJ_MASTER_KEY;
        points = SCORE_KEY_COLLECT;}
    else if(symbol==ENT_FUSE){
        objective = OBJ_FUSE_COLLECTED;}
    else if(symbol==ENT_LIFT_PASS){
        objective = OBJ_LIFT_PASS;
        points = SCORE_LIFT_PASS;}
    else if(symbol==ENT_CAT_CARRIER){
        objective = OBJ_CAT_CARRIER;}
    else if(symbol==ENT_CABINET_TRAIN_KEY){
        objective = OBJ_TRAIN_KEY;
        points = SCORE_TRAIN_KEY;}
    if(objective!=-1){
        if(objectives[objective]==false){
            objectives[objective] = true;
            applyScoreDelta(score, points);}}
    cout<<COLOR_GREEN<<getEntityName(symbol)<<" collected."<<COLOR_CYAN<<endl;
    valid = true;
    return valid;
}
bool handleInspectCommand(int currentfloor, int currentroom, int& energy, int& time, const char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycount, bool objectives[NUM_OBJECTIVES], int& score){
    bool valid = false;
    if(entitycount<0 || entitycount>MAX_ENTITIES_PER_ROOM) return valid;
    if(currentfloor>NUM_FLOORS  || currentfloor<1 || currentroom<1 || currentroom>ROOMS_PER_FLOOR)
        return valid;
    if(energy<=0 || time<=0) return valid;
    applyResourceDelta(energy, time, COST_INSPECT_ENERGY, COST_INSPECT_TIME);
    renderRoomDetails(currentfloor, currentroom, roomentities, entitycount);
    for(int i=0; i<entitycount; i++){
        char symbol = roomentities[currentfloor-1][currentroom-1][i];
        int objective = -1;
        if(symbol==ENT_CLUE_4){
            objective = OBJ_CLUE_4;}
        else if(symbol==ENT_CLUE_2){
            objective = OBJ_CLUE_2;}
        else if(symbol==ENT_CLUE_7){
            objective = OBJ_CLUE_7;}
        if(objective!=-1){
            if(objectives[objective]==false){
                objectives[objective] = true;
                applyScoreDelta(score, SCORE_CLUE_FOUND);
                cout<<COLOR_GREEN<<"Discovered "<<getEntityName(symbol)<<". Recorded for the cabinet code."<<COLOR_CYAN<<endl;
            }
        }
    }
    valid = true;
    return valid;
}

bool checkEndConditions(int energy, int time, const bool objectives[NUM_OBJECTIVES]){
    bool ended = false;
    if(energy<=0 || time<=0){
        ended = true;}
    if(objectives[OBJ_MISSION_WON] || objectives[OBJ_MISSION_FAILED]){
        ended = true;}
    return ended;
}
bool handleUseCommand(char symbol, int currentfloor, int currentroom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objectives[NUM_OBJECTIVES]){
    bool valid = false;
    if(energy<=0 || time<=0) return valid;
    if(hasItem(inventory, inventorycount, symbol)==false){
        cout<<COLOR_YELLOW<<"You do not have that item in your inventory."<<COLOR_CYAN<<endl;
        return valid;}
    if(symbol==ENT_MEDICAL_KIT){
        if(currentfloor!=4 || currentroom!=1){
            cout<<COLOR_YELLOW<<"Use the Medical Kit at F4-R1 to rescue the passenger."<<COLOR_CYAN<<endl;}
        else if(objectives[OBJ_PASSENGER_RESCUED]){
            cout<<COLOR_YELLOW<<"The passenger has already been rescued."<<COLOR_CYAN<<endl;}
        else{
            objectives[OBJ_PASSENGER_RESCUED] = true;
            applyScoreDelta(score, SCORE_RESCUE_PASSENGER);
            cout<<COLOR_GREEN<<"Passenger rescued successfully!"<<COLOR_CYAN<<endl;
            valid = true;}}
    else if(symbol==ENT_CAT_CARRIER){
        if(currentfloor!=3 || currentroom!=3){
            cout<<COLOR_YELLOW<<"Use the Cat Carrier at F3-R3 to secure the cat."<<COLOR_CYAN<<endl;}
        else if(objectives[OBJ_CAT_SECURED]){
            cout<<COLOR_YELLOW<<"The cat has already been secured."<<COLOR_CYAN<<endl;}
        else{
            objectives[OBJ_CAT_SECURED] = true;
            applyScoreDelta(score, SCORE_SECURE_CAT);
            cout<<COLOR_GREEN<<"Cat secured safely in the carrier!"<<COLOR_CYAN<<endl;
            valid = true;}}
    else if(symbol==ENT_FUSE){
        if(currentfloor==3 && currentroom==4){
            valid = installFuseControlPanel(inventory, inventorycount, objectives, score);
            if(valid){
                cout<<COLOR_GREEN<<"Fuse installed. Lift 2 is repaired; carry the Lift Pass to use it."<<COLOR_CYAN<<endl;}
            else{
                cout<<COLOR_YELLOW<<"The Fuse is already installed."<<COLOR_CYAN<<endl;}}
        else{
            cout<<COLOR_YELLOW<<"Install the Fuse at the Control Panel in F3-R4."<<COLOR_CYAN<<endl;}}
    else if(symbol==ENT_CABINET_TRAIN_KEY){
        if(currentfloor!=5 || currentroom!=2){
            cout<<COLOR_YELLOW<<"Use the Train Key at F5-R2 to prepare the train."<<COLOR_CYAN<<endl;}
        else if(objectives[OBJ_TRAIN_PREPARED]){
            cout<<COLOR_YELLOW<<"The train is already prepared."<<COLOR_CYAN<<endl;}
        else{
            objectives[OBJ_TRAIN_PREPARED] = true;
            applyScoreDelta(score, SCORE_PREPARE_TRAIN);
            cout<<COLOR_GREEN<<"Train prepared. Both rescues must be complete to win at the platform."<<COLOR_CYAN<<endl;
            valid = true;}}
    else{
        cout<<"This item works automatically when collected or carried."<<endl;}
    if(valid){
        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);}
    return valid;
}

bool handleUnlockCabinetCommand(const char* code, int currentfloor, int currentroom, bool objectives[NUM_OBJECTIVES], int& score, char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int& entitycount){
    bool valid = false;
    if(currentfloor!=5 || currentroom!=1){
        cout<<COLOR_YELLOW<<"The cabinet is in the Security Room, F5-R1."<<COLOR_CYAN<<endl;
        return valid;}
    if(objectives[OBJ_CABINET_UNLOCKED]){
        cout<<COLOR_YELLOW<<"The cabinet is already unlocked."<<COLOR_CYAN<<endl;
        return valid;}
    if(objectives[OBJ_CLUE_4]==false || objectives[OBJ_CLUE_2]==false || objectives[OBJ_CLUE_7]==false){
        cout<<COLOR_YELLOW<<"Find all three clue digits before unlocking the cabinet."<<COLOR_CYAN<<endl;
        return valid;}
    if(verifyCabinetCode(code, objectives)==false){
        cout<<COLOR_RED<<"Incorrect cabinet code. Check your discovered clues."<<COLOR_CYAN<<endl;
        return valid;}
    bool found = false;
    for(int i=0; i<entitycount; i++){
        if(roomentities[currentfloor-1][currentroom-1][i]==ENT_CABINET_TRAIN_KEY){
            found = true;
            break;}}
    if(found){
        objectives[OBJ_CABINET_UNLOCKED] = true;
        applyScoreDelta(score, SCORE_CABINET_UNLOCK);
        cout<<COLOR_GREEN<<"Cabinet unlocked! Collect ^ to take the Train Key."<<COLOR_CYAN<<endl;
        valid = true;}
    else{
        cout<<COLOR_YELLOW<<"The cabinet is not present in this room."<<COLOR_CYAN<<endl;}
    return valid;
}

void pauseBeforeNextTurn(){
    bool proceed = false;
    int answer;
    while(proceed==false){
        cout<<COLOR_HEADING<<"Enter 1 to continue: "<<COLOR_CYAN;
        cin>>answer;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<COLOR_RED<<"Please enter a number."<<COLOR_CYAN<<endl;}
        else if(answer==1){
            proceed = true;}
        else{
            cout<<COLOR_YELLOW<<"Please enter 1."<<COLOR_CYAN<<endl;}
    }
}

void runSimulation(int& playerfloor, int& playerroom, int& energy, int& time, int& score, char inventory[MAX_INVENTORY_CAPACITY], int& inventorycount, bool objectives[NUM_OBJECTIVES], int& trips, char horizontalconn[NUM_FLOORS][ROOMS_PER_FLOOR - 1], char roomentities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM], int entitycounts[NUM_FLOORS][ROOMS_PER_FLOOR]){
    printHeader("START YOUR MISSION");
    cout<<"Rescue the passenger and cat, obtain the Train Key, and prepare the train."<<endl;
    cout<<"Choose a starting floor (1-5) and room (1-4)."<<endl;
    
    int actioncounts[6] = {};
    int energynet = 0, timenet = 0;
    bool selected = false;
    while(selected==false){
        cout<<COLOR_HEADING<<"Enter starting floor and room: "<<COLOR_CYAN;
        if(cin>>playerfloor>>playerroom){
            selected = validateStartingRoom(playerfloor, playerroom, horizontalconn);
            if(selected==false){
                cout<<COLOR_RED<<"Invalid starting room."<<COLOR_CYAN<<endl;}}
        else{
            if(cin.eof()){
                writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, false);
                return;}
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<COLOR_RED<<"Only Enter numbers."<<COLOR_CYAN<<endl;}}
    bool quit = false;
    while(quit==false && checkEndConditions(energy, time, objectives)==false){
        clearScreen();
        renderAsciiBuilding(playerfloor, playerroom, roomentities, entitycounts);
        renderDashboard(playerfloor, playerroom, energy, time, score, inventory, inventorycount, trips);
        cout<<endl;
        cout<<COLOR_HEADING<<"--------------------------- COMMANDS ---------------------------"<<COLOR_CYAN<<endl;
        cout<<"  1  Move                                  6  Building Map"<<endl;
        cout<<"  2  Inspect Room                          7  Objectives"<<endl;
        cout<<"  3  Collect Item                          8  Save Game"<<endl;
        cout<<"  4  Use Item                              9  Load Game"<<endl;
        cout<<"  5  Unlock Cabinet                       10  Symbols & Help"<<endl;
        cout<<"                            0  Quit"<<endl;
        cout<<COLOR_CYAN<<"----------------------------------------------------------------"<<endl;
        cout<<COLOR_HEADING<<"Choice: "<<COLOR_CYAN;
        int choice;
        if(!(cin>>choice)){
            if(cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            cout<<COLOR_RED<<"Enter a number."<<COLOR_CYAN<<endl;
            pauseBeforeNextTurn();
            continue;}
        int oldenergy = energy, oldtime = time, oldscore = score;
        bool valid = false;
        bool action = false;
        if(choice==1){
            action = true;
            int targetfloor, targetroom;
            cout<<COLOR_HEADING<<"Enter destination floor and room: "<<COLOR_CYAN;
            if(cin>>targetfloor>>targetroom){
                valid = handleMoveCommand(targetfloor, targetroom, playerfloor, playerroom, energy, time, horizontalconn, inventory, inventorycount, trips, objectives[OBJ_LIFT2_ACTIVE]);}}
        else if(choice==2){
            action = true;
            valid = handleInspectCommand(playerfloor, playerroom, energy, time, roomentities, entitycounts[playerfloor-1][playerroom-1], objectives, score);}
        else if(choice==3){
            action = true;
            char symbol;
            cout<<COLOR_HEADING<<"Enter item symbol: "<<COLOR_CYAN;
            if(cin>>symbol){
                valid = handleCollectCommand(symbol, playerfloor, playerroom, energy, time, score, roomentities, entitycounts[playerfloor-1][playerroom-1], inventory, inventorycount, objectives);
                if(valid && energy>0 && time>0){
                    if(symbol==ENT_ENERGY_PACK){
                        applyResourceDelta(energy, time, BONUS_ENERGY_PACK, 0);
                        removeItem(inventory, inventorycount, symbol);}
                    else if(symbol==ENT_EMERGENCY_TOOLKIT){
                        applyResourceDelta(energy, time, BONUS_EMERGENCY_TOOLKIT, 0);
                        removeItem(inventory, inventorycount, symbol);}
                    else if(symbol==ENT_OBSERVATION_TOKEN){
                        applyResourceDelta(energy, time, 0, BONUS_OBSERVATION_TOKEN);
                        removeItem(inventory, inventorycount, symbol);}
                    else if(symbol==ENT_EMERGENCY_CARD){
                        trips = 3;
                        cout<<COLOR_GREEN<<"Emergency Access Card ready: 3 emergency Lift 2 trips available."<<COLOR_CYAN<<endl;}
                    if(symbol==ENT_ENERGY_PACK || symbol==ENT_EMERGENCY_TOOLKIT || symbol==ENT_OBSERVATION_TOKEN){
                        cout<<COLOR_GREEN<<"Pickup bonus applied automatically, up to the resource limit."<<COLOR_CYAN<<endl;
                    }
                }
            }
        }
        else if(choice==4){
            action = true;
            char symbol;
            cout<<COLOR_HEADING<<"Enter item symbol: "<<COLOR_CYAN;
            if(cin>>symbol){
                valid = handleUseCommand(symbol, playerfloor, playerroom, energy, time, score, inventory, inventorycount, objectives);}}
        else if(choice==5){
            action = true;
            char code[MAX_LINE_LEN];
            cout<<COLOR_HEADING<<"Enter cabinet code: "<<COLOR_CYAN;
            cin.ignore(1000, '\n');
            if(cin.getline(code, MAX_LINE_LEN)){
                if(energy>0 && time>0){
                    valid = handleUnlockCabinetCommand(code, playerfloor, playerroom, objectives, score, roomentities, entitycounts[playerfloor-1][playerroom-1]);
                    if(valid){
                        applyResourceDelta(energy, time, COST_ITEM_USE_ENERGY, COST_ITEM_USE_TIME);
                    }
                }
            }
        }
        else if(choice==6){
            renderAsciiBuilding(playerfloor, playerroom, roomentities, entitycounts);}
        else if(choice==7){
            renderObjectivesChecklist(objectives);}
        else if(choice==8){
            if(saveGameStateToFile("out/savegame.txt", playerfloor, playerroom, energy, time, score, inventory, inventorycount, objectives, trips, roomentities, entitycounts)){
                cout<<COLOR_GREEN<<"Game saved."<<COLOR_CYAN<<endl;}
            else{
                cout<<COLOR_RED<<"Could not save game."<<COLOR_CYAN<<endl;}}
        else if(choice==9){
            if(loadGameStateFromFile("out/savegame.txt", playerfloor, playerroom, energy, time, score, inventory, inventorycount, objectives, trips, roomentities, entitycounts)){
                cout<<COLOR_GREEN<<"Game loaded. Session counters continue for this program run."<<COLOR_CYAN<<endl;}
            else{
                cout<<COLOR_RED<<"Could not load game. Your current state is unchanged."<<COLOR_CYAN<<endl;}}
        else if(choice==10){
            showhelp();}
        else if(choice==0){
            cout<<"Leaving the session. Your last manual save is kept."<<endl;
            quit = true;}
        else{
            cout<<COLOR_RED<<"Invalid choice."<<COLOR_CYAN<<endl;}
        if(cin.fail()){
            if(cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');}
        if(action){
            if(valid){
                actioncounts[choice-1]++;
                energynet += energy-oldenergy;
                timenet += time-oldtime;
                cout<<"Resource change: Energy ";
                if(energy-oldenergy>0) cout<<COLOR_GREEN;
                else if(energy-oldenergy<0) cout<<COLOR_YELLOW;
                if(energy-oldenergy>0){
                    cout<<'+';}
                cout<<energy-oldenergy<<COLOR_CYAN<<" | Time ";
                if(time-oldtime>0) cout<<COLOR_GREEN;
                else if(time-oldtime<0) cout<<COLOR_YELLOW;
                if(time-oldtime>0){
                    cout<<'+';}
                cout<<time-oldtime<<COLOR_CYAN<<endl;
                if(score>oldscore){
                    cout<<COLOR_GREEN<<"Score gained: +"<<score-oldscore<<COLOR_CYAN<<endl;}}
            else{
                actioncounts[5]++;
                cout<<COLOR_YELLOW<<"Action not completed. No resources spent."<<COLOR_CYAN<<endl;}}
        if(energy<=0 || time<=0){
            objectives[OBJ_MISSION_FAILED] = true;
            objectives[OBJ_MISSION_WON] = false;}
        else if(objectives[OBJ_MISSION_FAILED]==false && objectives[OBJ_MISSION_WON]==false && objectives[OBJ_PASSENGER_RESCUED] && objectives[OBJ_CAT_SECURED] && objectives[OBJ_TRAIN_PREPARED] && playerfloor==5 && playerroom==2){
            objectives[OBJ_MISSION_WON] = true;
            applyScoreDelta(score, SCORE_MISSION_VICTORY);}
        if(checkEndConditions(energy, time, objectives)){
            if(action && valid){
                renderAsciiBuilding(playerfloor, playerroom, roomentities, entitycounts);}}
        else if(quit==false){
            pauseBeforeNextTurn();}
    }
    if(energy<=0 || time<=0){
        objectives[OBJ_MISSION_FAILED] = true;
        objectives[OBJ_MISSION_WON] = false;}
    printHeader("MISSION REPORT");
    if(objectives[OBJ_MISSION_WON]){
        cout<<COLOR_GREEN<<"RESULT       VICTORY - both rescues complete and train ready!"<<COLOR_CYAN<<endl;}
    else if(objectives[OBJ_MISSION_FAILED]){
        cout<<COLOR_RED<<"RESULT       MISSION FAILED"<<COLOR_CYAN<<endl;
        if(energy<=0){
            cout<<COLOR_RED<<"Reason       Energy depleted."<<COLOR_CYAN<<endl;}
        if(time<=0){
            cout<<COLOR_RED<<"Reason       Time depleted."<<COLOR_CYAN<<endl;}}
    else{
        cout<<COLOR_YELLOW<<"RESULT       SESSION ENDED - mission incomplete"<<COLOR_CYAN<<endl;}
    cout<<"Score        "<<score<<" / 520"<<endl;
    cout<<"Energy       "<<energy<<" / "<<MAX_ENERGY<<endl;
    cout<<"Time         "<<time<<" / "<<MAX_TIME<<endl;
    cout<<"Passenger    ";
    if(objectives[OBJ_PASSENGER_RESCUED]){
        cout<<COLOR_GREEN<<"Rescued"<<COLOR_CYAN<<endl;}
    else{
        cout<<COLOR_YELLOW<<"Not rescued"<<COLOR_CYAN<<endl;}
    cout<<"Cat          ";
    if(objectives[OBJ_CAT_SECURED]){
        cout<<COLOR_GREEN<<"Secured"<<COLOR_CYAN<<endl;}
    else{
        cout<<COLOR_YELLOW<<"Not secured"<<COLOR_CYAN<<endl;}
    cout<<"Train        ";
    if(objectives[OBJ_TRAIN_PREPARED]){
        cout<<COLOR_GREEN<<"Prepared"<<COLOR_CYAN<<endl;}
    else{
        cout<<COLOR_YELLOW<<"Not prepared"<<COLOR_CYAN<<endl;}
    int completed = 0;
    for(int i=0; i<OBJ_MISSION_WON; i++){
        if(objectives[i]){
            completed++;}}
    cout<<"Objectives   "<<completed<<" / "<<OBJ_MISSION_WON<<" completed"<<endl;
    cout<<COLOR_CYAN<<"----------------------------------------------------------------"<<endl;
    cout<<COLOR_CYAN<<"Session report: out/game_summary.txt"<<endl;
    writeGameSummaryReport("out/game_summary.txt", score, energy, time, objectives, objectives[OBJ_MISSION_WON]);
    ofstream audit("out/game_summary.txt", ios::app);
    if(audit.is_open()){
        audit<<endl<<"SESSION AUDIT - this program run only"<<endl;
        audit<<"Counters include actions before and after loading; they are not saved game progress."<<endl;
        const char* actions[6] = {"Successful moves", "Inspections", "Items collected", "Items used", "Cabinet unlocks", "Rejected actions"};
        for(int i=0; i<6; i++){
            audit<<actions[i]<<": "<<actioncounts[i]<<endl;}
        audit<<"Net energy change from actions: "<<energynet<<endl;
        audit<<"Net time change from actions: "<<timenet<<endl;
        audit.close();
        if(audit.fail()){
            cout<<COLOR_RED<<"Could not finish writing the session audit."<<COLOR_CYAN<<endl;}}
    else{
        cout<<COLOR_RED<<"Could not write the session report. Check that out/ exists."<<COLOR_CYAN<<endl;}
}
