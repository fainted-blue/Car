#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Car {
    string brand;
    int speed = 0, maxSpeed, fuel = 100, temp = 20, nitro = 2;
    double distance = 0;
    bool exploded = false;
public:
    Car(string b, int maxS) : brand(move(b)), maxSpeed(maxS) {}

    bool isExploded() const { return exploded; }

    void accelerate(int gas, bool useNitro = false) {
        if (exploded || gas <= 0) return;
        if (fuel <= 0) { cout << "Out of fuel!\n"; return; }
        int limit = maxSpeed;
        if (useNitro && nitro > 0) { --nitro; limit += 40; temp += 25; cout << "NITRO!\n"; }
        speed = min(speed + gas, limit);
        fuel  = max(fuel - gas / 5, 0);
        temp += speed > maxSpeed * 0.9 ? 15 : 3;
        if (temp > 120) { exploded = true; cout << brand << " exploded!\n"; }
        else if (temp > 90) cout << "Warning: engine overheating!\n";
    }

    void decelerate(int brake) {
        if (exploded || brake <= 0) return;
        speed = max(speed - brake, 0);
        temp  = max(temp - 8, 20);
        cout << (speed == 0 ? "Stopped.\n" : "Braking...\n");
    }

    void tick() { distance += speed / 10.0; }

    void show() const {
        cout << brand << " | " << speed << " km/h | fuel " << fuel
             << " | temp " << temp << " | dist " << distance << " m\n";
    }
};

// run: main
int main() {
    Car car("F1 | RB19", 378);
    char cmd;
    while (!car.isExploded() && cin >> cmd && cmd != 'q') {
        if (cmd == 'w') car.accelerate(50);
        else if (cmd == 'n') car.accelerate(50, true);
        else if (cmd == 's') car.decelerate(60);
        car.tick();
        car.show();
    }
}