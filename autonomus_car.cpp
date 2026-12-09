#include <iostream>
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
    string get_id() const { 
        return id;
    }
    char get_glyph() const {
        return glyph;
    }
    position get_pos() const {
        return pos;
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
        : StaticObject(id, 'L', pos), state(state), tick(0) {}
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
