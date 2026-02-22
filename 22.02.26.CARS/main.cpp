#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <semaphore>
#include <string>
#include <mutex>

using namespace std;

counting_semaphore<3> parking_slots(3);
mutex cout_mtx;

class Car {
private:
    string name;
    string license_plate;
    string color;

public:
    Car(string n, string lp, string c) : name(n), license_plate(lp), color(c) {}

    void park(int id) const {
        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "[Car " << id << "] " << color << " " << name
                << " (" << license_plate << ") approached the gate." << endl;
        }

        parking_slots.acquire();

        {
            lock_guard<mutex> lock(cout_mtx);
            cout << ">>> [Car " << id << "] ENTERED and parked. (Slot occupied)" << endl;
        }

        this_thread::sleep_for(chrono::seconds(1));

        {
            lock_guard<mutex> lock(cout_mtx);
            cout << "<<< [Car " << id << "] LEFT. (Slot freed)" << endl;
        }

        parking_slots.release();
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    vector<Car> cars = {
        Car("Toyota", "A111AA", "White"),
        Car("BMW", "B222BB", "Black"),
        Car("Audi", "C333CC", "Blue"),
        Car("Mercedes", "K444KK", "Grey"),
        Car("Lada", "E555EE", "Purple"),
        Car("Tesla", "M666MM", "Red")
    };

    vector<thread> threads;

    for (int i = 0; i < (int)cars.size(); ++i) {
        threads.emplace_back(&Car::park, &cars[i], i + 1);
    }

    for (auto& t : threads) {
        t.join();
    }

    cout << "\nParking is empty. All cars have been processed." << endl;

    return 0;
}