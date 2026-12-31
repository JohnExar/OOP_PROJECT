#pragma once
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <map>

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
struct SensorReading{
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

    string objectType(WorldObject* o) {
        if(dynamic_cast<MovingCar*>(o))    return "CAR";
        if(dynamic_cast<MovingBike*>(o))   return "BIKE";
        if(dynamic_cast<ParkedCar*>(o))    return "PARKED";
        if(dynamic_cast<TrafficSign*>(o))  return "SIGN";
        if(dynamic_cast<TrafficLight*>(o)) return "LIGHT";
        return "UNKNOWN";
    }
    SensorReading make(WorldObject* obj, int dist) {
        SensorReading r;
        r.distance = dist;
        r.type = objectType(obj);
        r.objectId = obj->get_id();
        r.confidence = confidence(dist, r.type);
        return r;
    }
    double confidence(int dist, const string& type) {
        double ratio = static_cast<double>(dist) / range;
        double dist_fact = 1.0 - (ratio * ratio);
        if (dist_fact < 0.0) dist_fact = 0.0;
        double base_acc = (distAccuracy+typeAccuracy)/2;
        double cat_fact = getCategoryFactor(type);
        double noise = ((rand()%101)/1000.0) - 0.05;
        double conf = dist_fact*base_acc*cat_fact+noise;
        if(conf > 1.0) return 1.0;
        if(conf < 0.0) return 0.0;
        return conf;
    }
public:
    Sensor(const string& id, int range, double distAccuracy, double typeAccuracy)
        :id(id), range(range), distAccuracy(distAccuracy), typeAccuracy(typeAccuracy){}
    virtual ~Sensor(){
        cout << "[−SENSOR: " << id << " ] Sensor destroyed − No further data from me!" << endl;
    }
    string get_id() const {return id;}
    int get_range() const {return range;}
    double get_distAccuracy() const {return distAccuracy;}
    double get_typeAccuracy() const {return typeAccuracy;}
    virtual vector<SensorReading> sense(const vector<WorldObject*>& obj, position carPos, position carDir) = 0;
    virtual double getCategoryFactor(const string &type) const = 0;
};


class LidarSensor : public Sensor {
public:
    LidarSensor(const string& id) : Sensor(id, 9, 0.99, 0.95) {
        cout << "[+LIDAR: " << id << "] Lidar sensor ready - Sensing with pew pews!" << endl;
    }
    double getCategoryFactor(const string& type) const override {
        if(type == "CAR" || type == "PARKED") return 0.99;
        if(type == "BIKE") return 0.95;
        return 0.87;
    }
    vector<SensorReading> sense(const vector<WorldObject*>& obj, position carPos, position carDir) override {
        vector<SensorReading> ans;
        for(int i = 0; i < obj.size(); i++) {
            position pos = obj[i]->get_pos();
            int dx = abs(carPos.X-pos.X), dy = abs(carPos.Y-pos.Y);
            if(dx <= 4 && dy <= 4) {
                int dist = dx+dy;
                SensorReading r = make(obj[i], dist);
                ans.push_back(r);
            }
        }
        return ans;
    }
};

class RadarSensor : public Sensor {
public:
    RadarSensor(const string& id) : Sensor(id, 12, 0.95, 0.95) {
        cout << "[+RADAR: " << id << "] Radar sensor ready - I'm a Radio star!" << endl;
    }
    double getCategoryFactor(const string& type) const override {
        if(type == "CAR") return 0.99;
        if(type == "BIKE") return 0.87;
        return 0.75;
    }
    vector<SensorReading> sense(const vector<WorldObject*>& obj, position carPos, position carDir) override {
        vector<SensorReading> ans;
        for(int i = 0; i < obj.size(); i++) {
            MovingObject* move = dynamic_cast<MovingObject*>(obj[i]);
            if(move == NULL) continue;
            position pos = obj[i]->get_pos();
            for(int j = 1; j <= range; j++) {
                if(pos.X == carPos.X+j*carDir.X && pos.Y == carPos.Y+j*carDir.Y) {
                    SensorReading r = make(move, j);
                    r.speed = move->get_speed();
                    r.dir = move->get_dir();
                    ans.push_back(r);
                    break;
                }
            }
        }
        return ans;
    }
};

class CameraSensor : public Sensor {
public:
    CameraSensor(const string& id)
    : Sensor(id, 7, 0.87, 0.95){
    cout << "[+" << id << "] Camera sensor ready - Say cheese!" << endl;
    }
    ~CameraSensor() override = default;
    double getCategoryFactor(const string& type) const override {
        if(type == "LIGHT" || type == "SIGN") return 0.99;
        if(type == "CAR" || type == "PARKED") return 0.95;
        if(type == "BIKE") return 0.87;
        return 0.75;
    }
    vector<SensorReading> sense(const vector<WorldObject*> &objects, position carPos, position carDir) override
    {
        vector<SensorReading> readings;
        for (size_t i = 0; i < objects.size(); i++) {
            WorldObject* obj = objects[i];
            int dx = obj->get_pos().X - carPos.X;
            int dy = obj->get_pos().Y - carPos.Y;
            int forward = dx * carDir.X + dy * carDir.Y;
            int sideways = abs(dx * carDir.Y - dy * carDir.X);
            if (forward >= 1 && forward <= range && sideways <= 3) {
                int dist = abs(dx) + abs(dy);
                SensorReading r = make(obj, dist);
                r.pos = obj->get_pos();
                if (MovingObject* mov = dynamic_cast<MovingObject*>(obj)){
                    r.speed = mov->get_speed();
                    r.dir = mov->get_dir();
                }else if (TrafficLight* tl = dynamic_cast<TrafficLight*>(obj)){
                    r.trafficLight = tl->get_state();
                }else if (TrafficSign* ts = dynamic_cast<TrafficSign*>(obj)){
                    r.signText = ts->get_sign();
                }
                readings.push_back(r);
            }
        }
        return readings;
    }
};

class SensorFusingEngine {
private:
    double minConfidence;
public:
    SensorFusingEngine(double conf = 40) : minConfidence(conf/100.0) {}
    vector<SensorReading> fuseSensorData(const vector<SensorReading>& rawReadings) const {
        map<string, vector<SensorReading> > grouped;
        for (size_t i = 0; i < rawReadings.size(); i++) {
            grouped[rawReadings[i].objectId].push_back(rawReadings[i]);
        }
        vector<SensorReading> ans;
        for(const auto& id : grouped) {
            const vector<SensorReading>& sr = id.Y;
            SensorReading fuse;
            int distance = -1, speed = -1;
            position pos = {-1, -1}, dir = {-1, -1};
            string type = sr[0].type, objectId = id.X, signText = "N/A", trafficLight = "N/A";
            double confidence = 0.0;
            bool valid = false;
            for(int i = 0; i < sr.size(); i++) {
                if(sr[i].confidence < minConfidence && sr[i].type != "BIKE") continue;
                valid = true;
                if(distance == -1) distance = sr[i].distance;
                else if(sr[i].distance != -1 && distance != sr[i].distance && confidence < sr[i].confidence)
                    distance = sr[i].distance;
                if(speed == -1) speed = sr[i].speed;
                else if(sr[i].speed != -1 && speed != sr[i].speed && confidence < sr[i].confidence)
                    speed = sr[i].speed;
                if(pos.X == -1) pos = sr[i].pos;
                else if(sr[i].pos.X != -1 && pos != sr[i].pos && confidence < sr[i].confidence)
                    pos = sr[i].pos;
                if(dir == position{-1, -1}) dir = sr[i].dir;
                else if(sr[i].dir != position{-1, -1} && dir != sr[i].dir && confidence < sr[i].confidence)
                    dir = sr[i].dir;
                if(signText == "N/A") signText = sr[i].signText;
                else if(sr[i].signText != "N/A" && signText != sr[i].signText && confidence < sr[i].confidence)
                    signText = sr[i].signText;
                if(trafficLight == "N/A") trafficLight = sr[i].trafficLight;
                else if(sr[i].trafficLight != "N/A" && trafficLight != sr[i].trafficLight && confidence < sr[i].confidence)
                    trafficLight = sr[i].trafficLight;
                confidence = max(confidence, sr[i].confidence);
            }
            fuse.distance = distance, fuse.speed = speed, fuse.pos = pos, fuse.dir = dir;
            fuse.type = type, fuse.objectId = objectId, fuse.signText = signText, fuse.trafficLight = trafficLight;
            fuse.confidence = confidence;
            if(valid)
                ans.push_back(fuse);
        }
        return ans;
    }

};

class NavigationSystem {
private:
    vector<position> targets;
    int current_id;
    SensorFusingEngine fusionEngine;
    vector<SensorReading> fusedData;

    bool isAhead(position carPos, position dir, position objPos) const {
        int dx = objPos.X - carPos.X;
        int dy = objPos.Y - carPos.Y;
        int forward = dx * dir.X + dy * dir.Y;
        int sideways = dx * dir.Y - dy * dir.X;
        return forward > 0 && sideways == 0;
    }
public:
    NavigationSystem(const vector<position> &targets, int current_id = 0, double minConf = 40) : targets(targets), current_id(current_id), fusionEngine(minConf){
        cout << "[+NAV: < id > ] Hello , I 'll be your GPS today" << endl;
    }
    ~NavigationSystem() {
        cout << "[-NAV: < id > ] You've arrived! Shutting down ..." << endl;
    }
    void updateSensorData(const vector<SensorReading>& rawReadings) {
        fusedData = fusionEngine.fuseSensorData(rawReadings);
    }
    bool hasArrived() const {
        return current_id >= (int)targets.size();
    }
    pair<position, int> makeDecision(position pos, position dir, SpeedState st) {
        pair<position, int> ans;
        ans = {dir, 0};
        while (current_id < (int)targets.size() && pos == targets[current_id]) {
            current_id++;
        }
        if (current_id >= (int)targets.size()) {
            if (st != STOPPED) ans.Y = -1;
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
        for (size_t i = 0; i < fusedData.size(); i++) {
            const SensorReading& obj = fusedData[i];
            bool ahead = false;
            if (obj.pos.X != -1 && obj.pos.Y != -1) {
                ahead = isAhead(pos, direction, obj.pos);
            } else if (obj.speed >= 0 && direction == dir) {
                ahead = true;
            }
            if (!ahead) continue;
            if (obj.type == "LIGHT" && (obj.trafficLight == "RED" || obj.trafficLight == "YELLOW") && obj.distance <= 3) {
                if (st != STOPPED) ans.Y = -1;
                return ans;
            }
            if ((obj.type == "CAR" || obj.type == "BIKE") && obj.distance <= 2) {
                if (st != STOPPED) ans.Y = -1;
                return ans;
            }
            if (obj.type == "SIGN" && obj.signText == "STOP" && obj.distance <= 2) {
                if (st != STOPPED) ans.Y = -1;
                return ans;
            }
        }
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
    vector<Sensor*> sensors;
    vector<SensorReading> rawReadings;
public:
    SelfDrivingCar(const string &id, position pos, const vector<position> &targets, position dir = {1, 0})
        : MovingObject(id, '@', pos, STOPPED, dir), nav(targets), decision({dir, 0}), speedState(STOPPED) {
        sensors.push_back(new LidarSensor("LIDAR:1"));
        sensors.push_back(new RadarSensor("RADAR:1"));
        sensors.push_back(new CameraSensor("CAMERA:1"));
    }

    ~SelfDrivingCar() override {
        for(int i = 0; i < sensors.size(); i++)
            delete sensors[i];
    }

    SpeedState get_speed_state() const{
        return speedState;
    }
    bool hasArrived() const {
        return nav.hasArrived();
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
    void collectSensors(const vector<WorldObject*>& obj) {
        rawReadings.clear();
        for(int i = 0; i < sensors.size(); i++) {
            vector<SensorReading> part = sensors[i]->sense(obj, pos, dir);
            for(int j = 0; j < part.size(); j++)
                rawReadings.push_back(part[j]);
        }
    }
    void syncNavigationSystem() {
        nav.updateSensorData(rawReadings);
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
    const vector<WorldObject*>& getObjects() const {
        return object;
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