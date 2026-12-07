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

};

class ParkedCar : public WorldObject {
private:

public:
    ParkedCar(const string& id, position pos)
        :WorldObject(id, 'P', pos) {}
};

class TrafficSign : public WorldObject {
private:
    string sign;
public:
    TrafficSign(const string& id, position pos, const string& sign)
        : WorldObject(id, 'S', pos), sign(sign) {}
};

class TrafficLight : public WorldObject {
private:
    string state;
public:
    TrafficLight(const string& id, position pos, const string& state = "RED")
        : WorldObject(id, 'L', pos), state(state) {}
};

class MovingCar : public WorldObject {
private:
    int vel;
    position dir;
public:
    MovingCar(const string& id, position pos, int vel, position dir)
        : WorldObject(id, 'C', pos), vel(vel), dir(dir) {}
};

class MovingBike : public WorldObject {
private:
    int vel;
    position dir;
public:
    MovingBike(const string& id, position pos, int vel, position dir)
        : WorldObject(id, 'B', pos), vel(vel), dir(dir) {}
};
