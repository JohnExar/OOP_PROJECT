#include <iostream>
#include <vector>
#include "autonomus_car.h"
using namespace std;

void printHelp() {
    cout << "Self-Driving Car Simulation" << endl;
    cout << "Usage:" << endl;
    cout << "  --seed <n>                   Random seed (default: current time)" << endl;
    cout << "  --dimX <n>                   World width (default: 40)" << endl;
    cout << "  --dimY <n>                   World height (default: 40)" << endl;
    cout << "  --numMovingCars <n>          Number of moving cars (default: 3)" << endl;
    cout << "  --numMovingBikes <n>         Number of moving bikes (default: 4)" << endl;
    cout << "  --numParkedCars <n>          Number of parked cars (default: 5)" << endl;
    cout << "  --numStopSigns <n>           Number of stop signs (default: 2)" << endl;
    cout << "  --numTrafficLights <n>       Number of traffic lights (default: 2)" << endl;
    cout << "  --simulationTicks <n>        Maximum simulation ticks (default: 100)" << endl;
    cout << "  --minConfidenceThreshold <n> Minimum confidence cutoff (default: 40)" << endl;
    cout << "  --gps <x1> <y1> [x2 y2 ...]  GPS target coordinates (required)" << endl;
    cout << "  --help                       Show this help message" << endl << endl;
    cout << "Example usage:" << endl;
    cout << "  ./oopproj_2025 --seed 12 --dimY 50 --gps 10 20 32 15" << endl;
}

int main(int argc, char*argv[]){
    unsigned int seed = static_cast<unsigned int>(time(nullptr));   //Default values
    int dimX = 40;
    int dimY = 40;
    int numMovingCars = 3;
    int numMovingBikes = 4;
    int numParkedCars = 5;
    int numStopSigns = 2;
    int numTrafficLights = 2;
    int simulationTicks = 100;
    int minConfidenceThreshold = 40;
    vector<position> gpsTargets;

    for (int i = 1; i < argc; ++i) {
        string arg = argv[i];

        if (arg == "--help") {
            printHelp();
            return 0;
        }
        else if (arg == "--seed" && i + 1 < argc) {
            seed = stoul(argv[++i]);
        }
        else if (arg == "--dimX" && i + 1 < argc) {
            dimX = stoi(argv[++i]);
        }
        else if (arg == "--dimY" && i + 1 < argc) {
            dimY = stoi(argv[++i]);
        }
        else if (arg == "--numMovingCars" && i + 1 < argc) {
            numMovingCars = stoi(argv[++i]);
        }
        else if (arg == "--numMovingBikes" && i + 1 < argc) {
            numMovingBikes = stoi(argv[++i]);
        }
        else if (arg == "--numParkedCars" && i + 1 < argc) {
            numParkedCars = stoi(argv[++i]);
        }
        else if (arg == "--numStopSigns" && i + 1 < argc) {
            numStopSigns = stoi(argv[++i]);
        }
        else if (arg == "--numTrafficLights" && i + 1 < argc) {
            numTrafficLights = stoi(argv[++i]);
        }
        else if (arg == "--simulationTicks" && i + 1 < argc) {
            simulationTicks = stoi(argv[++i]);
        }
        else if (arg == "--minConfidenceThreshold" && i + 1 < argc) {
            minConfidenceThreshold = stoi(argv[++i]);
        }
        else if (arg == "--gps") {
            while (i + 2 < argc) {
                int x = stoi(argv[++i]);
                int y = stoi(argv[++i]);
                gpsTargets.push_back({x, y});
            }
            if (i + 1 < argc) {
                cerr << "Error: Missing Y coordinate for last GPS target." << endl;
                printHelp();
                return 1;
            }
        }
        else {
            cerr << "Error: Unknown argument or missing value for " << arg << endl;
            printHelp();
            return 1;
        }
    }
    if (gpsTargets.empty()) {
        cerr << "Error: --gps target coordinates are required." << endl;
        printHelp();
        return 1;
    }
    srand(seed);    //Intitiating the seed
    cout << "Simulation started with:" << endl;
    cout << "  Seed: " << seed << endl;
    cout << "  Grid: " << dimX << "x" << dimY << endl;
    cout << "  Ticks: " << simulationTicks << endl;
    cout << "  Moving Cars: " << numMovingCars << ", Moving Bikes: " << numMovingBikes << endl;
    cout << "  Parked Cars: " << numParkedCars << ", Stop Signs: " << numStopSigns << endl;
    cout << "  Traffic Lights: " << numTrafficLights << ", Min Confidence: " << minConfidenceThreshold << endl;
    cout << "  GPS Targets: ";
    for (const auto& target : gpsTargets) {
        cout << "(" << target.first << "," << target.second << ") ";
    }
    cout << endl;
    vector<WorldObject*> objects;
    for (int i = 1; i <= numMovingCars; ++i) {
        objects.push_back(new MovingCar("CAR:" + to_string(i), {0, 0}, 2, {0, 0}));
    }
    for (int i = 1; i <= numMovingBikes; ++i) {
        objects.push_back(new MovingBike("BIKE:" + to_string(i), {0, 0}, 1, {0, 0}));
    }
    for (int i = 1; i <= numParkedCars; ++i) {
        objects.push_back(new ParkedCar("PARKED:" + to_string(i), {0, 0}));
    }
    for (int i = 1; i <= numStopSigns; ++i) {
        objects.push_back(new TrafficSign("SIGN:" + to_string(i), {0, 0}, "STOP"));
    }
    string lightStates[3] = {"RED", "GREEN", "YELLOW"};
    for (int i = 1; i <= numTrafficLights; ++i) {
        objects.push_back(new TrafficLight("LIGHT:" + to_string(i), {0, 0}, lightStates[rand() % 3]));
    }

    SelfDrivingCar car("SDC:1", {rand() % dimX, rand() % dimY}, gpsTargets);
    GridWorld world(objects, dimX, dimY, &car);
    world.visualization_full();
    for (int tick = 1; tick <= simulationTicks; ++tick) {
        cout << "\n=== Tick " << tick << " ===" << endl;
        world.update();
        car.update();
        if (!world.isInside(car.get_pos())) {
            cout << "Self-driving car moved out of bounds! Ending simulation." << endl;
            break;
        }
        world.visualization_pov(4, "centered");
    }
    world.visualization_full();
    return 0;
}