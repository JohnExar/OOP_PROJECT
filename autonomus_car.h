#pragma once
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>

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

class GridWorld {
private:
    int dimX, dimY;
    vector<WorldObject*> object;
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
    GridWorld(const vector<WorldObject*>& object, int dimX = 40, int dimY = 40) : dimX(dimX), dimY(dimY), object(object) {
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
    void visualization() {
        for(int j = dimY-1; j >= 0; j--) {
            for(int i = 0; i < dimX; i++) {
                position p = {i, j};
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
                cout << c;
            }
            cout << endl;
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