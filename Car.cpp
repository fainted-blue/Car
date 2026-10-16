// Initialization: standard C++ libraries
#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

// Class: Car
class Car {
private:
    // Variables: attributes (brand, speed, max speed, fuel, engine temperature, nitro count, distance traveled, explosion status)
    string brand;
    int speed = 0, maxSpeed, fuel = 100, temp = 20, nitro = 2;
    double distance = 0;
    bool exploded = false;

public:
    // Constructor: initialize brand and max speed
    Car(string b, int maxS) : brand(move(b)), maxSpeed(maxS) {}

    // Function: check if the car has exploded (getter)
    bool isExploded() const { return exploded; }

    // Function: accelerate
    void accelerate(int gas, bool useNitro = false) {
        if (exploded || gas <= 0) return;
        if (fuel <= 0) { cout << "Out of fuel!\n"; return; }
        
        int limit = maxSpeed;
        // if nitro is used and available, consume one, increase speed limit and raise temperature significantly
        if (useNitro && nitro > 0) { 
            --nitro; 
            limit += 40; 
            temp += 25; 
            cout << "NITRO!\n"; 
        }
        
        speed = min(speed + gas, limit);
        fuel  = max(fuel - gas / 5, 0);
        // increase temperature faster if operating near maximum speed
        temp += speed > maxSpeed * 0.9 ? 15 : 3;
        
        // check for engine explosion or overheating warning
        if (temp > 120) { 
            exploded = true; 
            cout << brand << " exploded!\n"; 
        }
        else if (temp > 90) {
            cout << "Warning: engine overheating!\n";
        }
    }

    // Function: decelerate
    void decelerate(int brake) {
        if (exploded || brake <= 0) return;
        speed = max(speed - brake, 0);
        temp  = max(temp - 8, 20);
        cout << (speed == 0 ? "Stopped.\n" : "Braking...\n");
    }

    // Function: update position/distance
    void tick() { 
        distance += speed / 10.0; 
    }

    // Function: display current car status
    void show() const {
        cout << brand << " | " << speed << " km/h | fuel " << fuel
             << " | temp " << temp << " | dist " << distance << " m\n";
    }
};

// Main function: simulate interactive loop
int main() {
    Car car("F1 | RB19", 378);
    char cmd;
    
    // Loop until the car explodes or the user presses 'q'
    while (!car.isExploded() && cin >> cmd && cmd != 'q') {
        if (cmd == 'w') car.accelerate(50);             // Normal acceleration
        else if (cmd == 'n') car.accelerate(50, true);  // Acceleration with nitro
        else if (cmd == 's') car.decelerate(60);        // Braking
        
        car.tick();
        car.show();
    }
    
    return 0;
}