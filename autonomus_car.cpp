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

};

class ParkedCar : public WorldObject {
private:

public:
};

class TrafficSign : public WorldObject {
private:
    string sign;
public:
};

class TrafficLight : public WorldObject {
private:
    string state;
public:
};

class MovingCar : public WorldObject {
private:
    int vel;
    position dir;
public:
};

class MovingBike : public WorldObject {
private:
    int vel;
    position dir;
public:
};
