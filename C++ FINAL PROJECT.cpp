#include <iostream>
#include <fstream>
#include <stdexcept>
using namespace std;

// -------------------- GLOBAL VARIABLE --------------------
string companyName = "Kabarak Transport Ltd.";   // Task 3 (Global variable)

// -------------------- BASE CLASS -------------------------
class Vehicle {
protected:
    string brand;
    string model;

public:
    static int count;  // Static variable for tracking vehicles

    Vehicle(string b, string m) {
        brand = b;
        model = m;
        count++;        // Increase count when a vehicle is created
    }

    virtual void displayInfo() {   // Will be overridden
        cout << "Brand: " << brand << ", Model: " << model << endl;
    }

    // -------- Task 4: updateModel() ------------
    void updateModel() {
        string newModel;
        cout << "Enter new model: ";
        cin >> newModel;    // local variable storing temporary new model

        model = newModel;   // update instance variable
    }

    // Method to export to file
    virtual void writeToFile(ofstream &out) {
        out << "Brand: " << brand << ", Model: " << model;
    }
};
int Vehicle::count = 0;  // Initialize static variable

// -------------------- DERIVED CLASS: CAR --------------------
class Car : public Vehicle {
private:
    int seats;

public:
    Car(string b, string m, int s) : Vehicle(b, m) {
        if (s < 0) throw invalid_argument("Seats cannot be negative!");
        seats = s;
    }

    void displayInfo() override {
        cout << "[CAR] Brand: " << brand
             << ", Model: " << model
             << ", Seats: " << seats << endl;
    }

    void writeToFile(ofstream &out) override {
        out << "[CAR] Brand: " << brand
            << ", Model: " << model
            << ", Seats: " << seats << endl;
    }
};

// -------------------- DERIVED CLASS: MOTORBIKE --------------------
class Motorbike : public Vehicle {
private:
    int engineCapacity;

public:
    Motorbike(string b, string m, int cc) : Vehicle(b, m) {
        if (cc < 0) throw invalid_argument("Engine capacity cannot be negative!");
        engineCapacity = cc;
    }

    void displayInfo() override {
        cout << "[BIKE] Brand: " << brand
             << ", Model: " << model
             << ", Engine: " << engineCapacity << "cc" << endl;
    }

    void writeToFile(ofstream &out) override {
        out << "[BIKE] Brand: " << brand
            << ", Model: " << model
            << ", Engine: " << engineCapacity << "cc" << endl;
    }
};

// --------------------------- MAIN PROGRAM ----------------------------
int main() {
    cout << "Company: " << companyName << endl;

    // ----------------- OBJECT CREATION WITH ERROR HANDLING -----------------
    Vehicle* vehicles[4];

    try {
        vehicles[0] = new Car("Toyota", "Corolla", 5);
        vehicles[1] = new Car("Mazda", "CX5", 7);

        vehicles[2] = new Motorbike("Honda", "CBR", 600);
        vehicles[3] = new Motorbike("Yamaha", "R1", 1000);
    }
    catch (exception &e) {
        cout << "Error: " << e.what() << endl;
        return 0;    // Stop program if incorrect data
    }

    // ----------------- DISPLAY USING POLYMORPHISM -----------------
    cout << "\n--- VEHICLE DETAILS (POLYMORPHISM) ---\n";
    for (int i = 0; i < 4; i++) {
        vehicles[i]->displayInfo();
    }

    // Show number of vehicles created
    cout << "\nTotal Vehicles Created: " << Vehicle::count << endl;

    // -------------------- WRITING TO FILE -------------------------
    ofstream outFile("vehicles.txt");
    if (!outFile) {
        cout << "Could not open file for writing!" << endl;
        return 0;
    }

    for (int i = 0; i < 4; i++) {
        vehicles[i]->writeToFile(outFile);
    }
    outFile.close();
    cout << "\nData successfully written to vehicles.txt\n";

    // -------------------- READING FROM FILE -------------------------
    cout << "\n--- READING FROM FILE ---\n";
    ifstream inFile("vehicles.txt");
    if (!inFile) {
        cout << "Could not open file for reading!" << endl;
        return 0;
    }

    string line;
    while (getline(inFile, line)) {
        cout << line << endl;
    }
    inFile.close();

    return 0;
}

