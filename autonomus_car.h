#pragma once
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cmath>

using namespace std;

typedef pair<int, int> position;
#define X first
#define Y second

class WorldObject {
protected:
    string id;
    char glyph;
    position pos;
public:
    WorldObject(const string& id, char glyph, position pos)
        : id(id), glyph(glyph), pos(pos) {}
    virtual ~WorldObject() = default;
    string get_id() const {
        return id;
    }
    char get_glyph() const {
        return glyph;
    }
    position get_pos() const {
        return pos;
    }
    void set_pos(int x, int y) {
        pos.X = x, pos.Y = y;
    }
    virtual void update() = 0;
};

class StaticObject : public WorldObject {
public:
    StaticObject(const string &id, char glyph, position pos) : WorldObject(id, glyph, pos) {}
};

class ParkedCar : public StaticObject {
private:

public:
    ParkedCar(const string& id, position pos)
        :StaticObject(id, 'P', pos) {}
    void update() override {}
};

class TrafficSign : public StaticObject {
private:
    string sign;
public:
    TrafficSign(const string &id, position pos, const string &sign)
        : StaticObject(id, 'S', pos), sign(sign) {}
    string get_sign() const {
        return sign;
    }
    void update() override {}
};

class TrafficLight : public StaticObject {
private:
    string state;
    int tick;
public:
    TrafficLight(const string &id, position pos, const string &state = "RED")
        : StaticObject(id, 'L', pos), state(state), tick(0) {
        if (state == "GREEN") {
            glyph ='G';
        }else if (state == "RED") {
            glyph = 'R';
        }else {
            glyph = 'Y';
        }
    }
    string get_state() const {
        return state;
    }
    void update() override {
        tick++;
        if(state == "RED" && tick == 4) state = "GREEN", glyph = 'G', tick = 0;
        else if(state == "GREEN" && tick == 8) state = "YELLOW", glyph = 'Y', tick = 0;
        else if(state == "YELLOW" && tick == 2) state = "RED", glyph = 'R', tick = 0;
    }
};

class MovingObject : public WorldObject {
protected:
    int speed;
    position dir;
public:
    MovingObject(const string &id, char glyph, position pos, int speed, position dir) 
        : WorldObject(id, glyph, pos), speed(speed), dir(dir) {}
    int get_speed() const {
        return speed;
    }
    position get_dir() const {
        return dir;
    }
    void set_dir(int x, int y) {
        dir.X = x, dir.Y = y;
    }
};

class MovingCar : public MovingObject {
public:
    MovingCar(const string& id, position pos, int vel, position dir)
        : MovingObject(id, 'C', pos, vel, dir) {}
    void update() override {
        pos.X += dir.X*speed, pos.Y += dir.Y*speed;
    }
};

class MovingBike : public MovingObject {
public:
    MovingBike(const string& id, position pos, int vel, position dir)
        : MovingObject(id, 'B', pos, vel, dir) {}
    void update() override {
        pos.X += dir.X*speed, pos.Y += dir.Y*speed;
    }
};

enum SpeedState {
    STOPPED = 0,
    HALF_SPEED = 1,
    FULL_SPEED = 2
};
struct Sensorreading{
    int distance = -1;
    position pos = {-1, -1};
    string type = "N/A";
    string objectId = "N/A";
    int speed = -1;
    position dir = {-1, -1};
    string signText = "N/A";
    string trafficLight = "N/A";
    double confidence = 0.0;
};

class Sensor {
protected:
    string id;
    int range;
    double distAccuracy;
    double typeAccuracy;
public:
    Sensor(const string& id, int range, double distAccuracy, double typeAccuracy)
        :id(id), range(range), distAccuracy(distAccuracy), typeAccuracy(typeAccuracy){}
    virtual ~Sensor(){
        cout << "[−SENSOR: < id > ] Sensor destroyed − No further data from me!" << endl;
    }
    string get_id() const {return id;}
    int get_range() const {return range;}
    double distAccuracy() const {return distAccuracy;}
    double typeAccuracy() const {return typeAccuracy;}
};

class NavigationSystem {
private:
    vector<position> targets;
    int current_id;
public:
    NavigationSystem(const vector<position> &targets, int current_id = 0) : targets(targets), current_id(current_id){
        cout << "[+NAV: < id > ] Hello , I 'll be your GPS today" << endl;
    }
    ~NavigationSystem() {
        cout << "[-NAV: < id > ] You've arrived! Shutting down ..." << endl;
    }
    pair<position, int> makeDecision(position pos, position dir, SpeedState st) {
        pair<position, int> ans;
        ans = {dir, 0};
        if(current_id < targets.size() && pos == targets[current_id])
            current_id++;
        if(current_id >= targets.size()) {
            if(st != STOPPED) ans.Y = -1;
            return ans;
        }
        int dx = targets[current_id].X-pos.X, dy = targets[current_id].Y-pos.Y;
        int dist = abs(dx)+abs(dy);
        position direction;
        if(dx > 0) direction = {1, 0};
        else if(dx < 0) direction = {-1, 0};
        else if(dy > 0) direction = {0, 1};
        else if(dy < 0) direction = {0, -1};
        ans.X = direction;
        if(dist > 5) {
            if(st != FULL_SPEED) ans.Y = 1;
        }
        else {
            if(st == STOPPED) ans.Y = 1;
            else if(st == FULL_SPEED) ans.Y = -1;
        }
        return ans;
    }
};

class SelfDrivingCar : public MovingObject {
private:
    SpeedState speedState;
    NavigationSystem nav;
    pair<position, int> decision;
public:
    SelfDrivingCar(const string &id, position pos, const vector<position> &targets, position dir = {1, 0})
        : MovingObject(id, '@', pos, STOPPED, dir), nav(targets), decision({dir, 0}), speedState(STOPPED) {}

    SpeedState get_speed_state() const{
        return speedState;
    }

    void accelerate() {
        if (speedState == STOPPED){
            speedState = HALF_SPEED;
        } else if (speedState == HALF_SPEED){
            speedState = FULL_SPEED;
        }
        speed = speedState;
    }
    void decelerate() {
        if (speedState == FULL_SPEED) {
            speedState = HALF_SPEED;
        }else if (speedState == HALF_SPEED){
            speedState = STOPPED;
        }
        speed = speedState;
    }
    void turn(position newDir) {
        dir = newDir;
    }
    void collectSensors() {

    }
    void syncNavigationSystem() {
        decision = nav.makeDecision(pos, dir, speedState);
    }
    void executeMovement() {
        if(decision.X != dir)
            turn(decision.X);
        if(decision.Y > 0)
            accelerate();
        else if(decision.Y < 0)
            decelerate();
        pos.X += dir.X * speed;
        pos.Y += dir.Y * speed;
    }
    void update() override {
        collectSensors();
        syncNavigationSystem();
        executeMovement();
    }
};

class GridWorld {
private:
    int dimX, dimY;
    vector<WorldObject*> object;
    SelfDrivingCar* car;
    int getPriority(char g) const {
        switch (g) {
            case '@': return 9;
            case 'R': return 8;
            case 'Y': return 7;
            case 'S': return 6;
            case 'B': return 5;
            case 'C': return 4;
            case 'G': return 3;
            case 'P': return 2;
            case '?': return 1;
            default:  return 0;
        }
    }
public:
    GridWorld(const vector<WorldObject*>& object, int dimX = 40, int dimY = 40, SelfDrivingCar* car = nullptr)
    : dimX(dimX), dimY(dimY), object(object), car(car) {
        cout << "Created World" << endl;
        for(int i = 0; i < object.size(); i++) {
            int x = rand()%dimX, y = rand()%dimY;
            int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};
            int pos = rand()%4;
            int dir_x = dx[pos], dir_y = dy[pos];
            object[i]->set_pos(x, y);

            if (MovingObject* mov = dynamic_cast<MovingObject*>(object[i])) {
                mov->set_dir(dir_x, dir_y);
            }
        }
    }
    ~GridWorld() {
        for(int i = 0; i < object.size(); i++)
            delete object[i];
        cout << "Destroyed World" << endl;
    }

    char print(position p) {
        if(car != NULL && car->get_pos() == p) return car->get_glyph();
        char c = ' ';
        int best = 0;
        for(int k = 0; k < object.size(); k++) {
            position pos = object[k]->get_pos();
            char ch = object[k]->get_glyph();
            int pr = getPriority(ch);
            if(p == pos) {
                if(best < pr)
                    best = pr, c = ch;
            }
        }
        return c;
    }
    void visualization_full() {
        for(int j = dimY-1; j >= 0; j--) {
            for(int i = 0; i < dimX; i++) {
                position p = {i, j};
                cout << print(p);
            }
            cout << endl;
        }
    }
    void visualization_pov(int radius, const string& mode) {
        position car_pos = car->get_pos();
        position car_dir = car->get_dir();
        if(mode == "centered") {
            for(int j = car_pos.Y+radius; j >= car_pos.Y-radius; j--) {
                for(int i = car_pos.X-radius; i <= car_pos.X+radius; i++) {
                    position p = {i, j};
                    if(isInside(p))
                        cout << print(p);
                    else
                        cout << 'X';
                }
                cout << endl;
            }
        } else if(mode == "front") {
            position right = {car_dir.Y, -car_dir.X};
            for(int i = radius; i >= 0; i--) {
                for(int j = -radius; j <= radius; j++) {
                    position p = {car_pos.X+i * car_dir.X + j * right.X, car_pos.Y+i * car_dir.Y + j * right.Y};
                    if(isInside(p))
                        cout << print(p);
                    else
                        cout << 'X';
                }
                cout << endl;
            }
        }
    }
    bool isInside(position p) {
        return p.X >= 0 && p.Y >= 0 && p.X < dimX && p.Y < dimY;
    }
    void update() {
        for (int i = 0; i < (int)object.size();){
            object[i]->update();
            position pos = object[i]->get_pos();
            if (!isInside(pos)){
                delete object[i];
                object.erase(object.begin() + i);
            }else{
                i++;
            }
        }
    }
};