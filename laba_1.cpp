#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Car {
public:
    string brand;
    string model;

    Car(string b, string m) : brand(b), model(m) {}
    
    void display() const {
        cout << brand << " " << model << endl;
    }
};

int main() {
    vector<Car> cars;
    ifstream file("C:\\viscode1\\audi_storage.txt");
    string line;

    while (getline(file, line)) {
        int space = line.find(' ');
        string brand = line.substr(0, space);
        string model = line.substr(space + 1);
        cars.push_back(Car(brand, model));
    }

    file.close();
    
    for (const auto& car : cars) {
        car.display();
    }
    
    return 0;
}
