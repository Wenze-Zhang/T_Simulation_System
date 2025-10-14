#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include <iomanip>
#include <limits>

#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"

using namespace std;

#define EPSILON 0.00000000001

//Global Time
double dGlobalTime = 0.0;

void vMission_1()
{
    //static elements
    Vehicle vehicle_1("A", 120);
    Vehicle vehicle_2("B", 60);

    //dynamic elements
    Vehicle* vehicle_3 = new Vehicle("C");
    Vehicle* vehicle_4 = new Vehicle("D");

    //Deletion of dynamic elements
    delete vehicle_3;
    delete vehicle_4;

    //Using SmartPointer 
    //unique
    auto a_ptr = make_unique<Vehicle>("E");
    auto b_ptr = make_unique<Vehicle>("F");
    //shared
    auto c_ptr = make_shared<Vehicle>("G");
    auto d_ptr = make_shared<Vehicle>("H");

    cout << "The number of reference before the allocation: " << c_ptr.use_count() << endl;
    auto e_ptr = c_ptr;
    cout << "The number of reference after the allocation: " << c_ptr.use_count() << endl;

    //Vector
    vector<unique_ptr<Vehicle>> v1;
    v1.push_back(move(a_ptr));
    v1.push_back(move(b_ptr));
    v1.clear();

    vector<shared_ptr<Vehicle>> v2;
    v2.push_back(move(c_ptr));
    v2.push_back(d_ptr);
    v2.clear();
}

void vMission_1a()
{
    //Vector stored with unique
    vector<unique_ptr<Vehicle>> vektor;
    vektor.push_back(make_unique<Vehicle>(Vehicle("A", 100)));
    vektor.push_back(make_unique<Vehicle>(Vehicle("B", 50)));
    vektor.push_back(make_unique<Vehicle>(Vehicle("C", 150)));

    for (dGlobalTime = 0.0; dGlobalTime <= 10.0; dGlobalTime += 0.1)
    {
        cout << "The global time is: " << dGlobalTime << endl;
        cout << endl;
        Vehicle::vKopf();

        for (size_t i = 0; i < vektor.size(); i++)
        {
            vektor[i]->vSimulate();
            vektor[i]->vOutput();
            cout << endl;
        }
        cout << endl;
    }
}

void vMission_2()
{
    vector<unique_ptr<Vehicle>> allvektor;
    allvektor.push_back(make_unique<Car>(Car("Audi", 100)));
    allvektor.push_back(make_unique<Car>(Car("BMW", 50)));
    allvektor.push_back(make_unique<Car>(Car("Cyber", 80, 12, 50)));
    allvektor.push_back(make_unique<Bike>(Bike("A", 30)));
    allvektor.push_back(make_unique<Bike>(Bike("B", 20)));
    allvektor.push_back(make_unique<Bike>(Bike("C", 15)));

    for (dGlobalTime = 0.0; dGlobalTime <= 15.0; dGlobalTime += 0.1)
    {
        cout << "The global time is: " << dGlobalTime << endl;
        cout << endl;
        Vehicle::vKopf();

        for (size_t i = 0; i < allvektor.size(); i++)
        {
            allvektor[i]->vSimulate();
            allvektor[i]->vOutput();
            cout << endl;
            if (fabs(dGlobalTime - 3) < EPSILON)
            {
                allvektor[i]->dTank(27.5);
            }
        }
        if (fabs(dGlobalTime - 3) < EPSILON)
        {
            cout << "Audi is tanked" << endl;
            cout << "BMW is tanked" << endl;
            cout << "Cyber is tanked" << endl;
            cout << endl;
        }
    }
}

void vMission_2b()
{
    //Read number of vehicles to simulate 
    cout << "Please input the number of cars to be generated : ";
    string sAnzCar;
    cin >> sAnzCar;

    cout << "Please input the number of bikes to be generated : ";
    string sAnzBike;
    cin >> sAnzBike;

    //Convert read values 
    int iAnzCar = stoi(sAnzCar);
    int iAnzBike = stoi(sAnzBike);

    //vector with vehicles 
    vector<unique_ptr<Vehicle>> allvektor;

    //Reading cars 
    cout << "Please input the data of the car: " << endl;
    for (int i = 0; i < iAnzCar; i++)
    {
        //Temporary variables for reading 
        string sName;
        string sMaxSpeed;
        string sTankVolumn;
        string sConsume;

        //Reading vehicle data 
        cout << "Name: ";
        cin >> sName;
        cout << "Max Speed: ";
        cin >> sMaxSpeed;
        cout << "TankVolumn: ";
        cin >> sTankVolumn;
        cout << "Consumption of oil: ";
        cin >> sConsume;

        //Convert input 
        double dMaxSpeed = stod(sMaxSpeed);
        double dTankVolumn = stod(sTankVolumn);
        double dConsume = stod(sConsume);

        allvektor.push_back(make_unique<Car>(sName, dMaxSpeed, dConsume, dTankVolumn));
    }

    //Reading bicycles  
    cout << "Please input the data of the bicylce: " << endl;
    for (int i = 0; i < iAnzBike; i++)
    {
        //Temporary variables for reading 
        string sMaxSpeed;
        string sName;

        //Reading vehicle data 
        cout << "Name: ";
        cin >> sName;
        cout << "Max Speed: ";
        cin >> sMaxSpeed;

        //Convert input 
        double dMaxSpeed = stod(sMaxSpeed);

        allvektor.push_back(make_unique<Bike>(sName, dMaxSpeed));
    }

    for (dGlobalTime = 0.0; dGlobalTime <= 15.0; dGlobalTime += 0.1)
    {
        cout << "The global time is: " << dGlobalTime << endl;
        cout << endl;
        Vehicle::vKopf();

        for (size_t i = 0; i < allvektor.size(); i++)
        {
            allvektor[i]->vSimulate();
            allvektor[i]->vOutput();
            cout << endl;
        }
        cout << endl;

        if (fabs(dGlobalTime - 3) < EPSILON)
        {
            cout << "Audi is with " << make_unique<Car>()->dTank(55) << " Liter tanked." << endl;
        }
    }
    system("pause");
}

void vMission_3()
{
    Car* pVehicle1 = new Car("Audi", 100);
    Car* pVehicle2 = new Car("BMW", 120, 12, 70);
    Bike* pVehicle3 = new Bike("Pegasus", 30);
    Bike* pVehicle4 = new Bike("Rixon", 20);

    Vehicle::vKopf();
    cout << *pVehicle1 << endl << *pVehicle2 << endl << *pVehicle3 << endl << *pVehicle4 << endl << endl;

    dGlobalTime += 1;
    pVehicle1->vSimulate();
    pVehicle2->vSimulate();
    cout << *pVehicle1 << endl << *pVehicle2 << endl;

    if (*pVehicle2 < *pVehicle1)
        cout << "Vehicle 2 has less distances than Vehicle 1." << endl << endl;
    else
        cout << "Vehicle 1 has less distances than Vehicle 2." << endl << endl;

    cout << "Vehicle 1 before: " << *pVehicle1 << endl;
    (*pVehicle1) = (*pVehicle2);
    cout << "Vehicle 1 after: " << *pVehicle1 << endl;

    cout << "Vehicle 3 before: " << *pVehicle3 << endl;
    (*pVehicle3) = (*pVehicle4);
    cout << "Vehicle 3 after: " << *pVehicle3 << endl;

    delete pVehicle1;
    delete pVehicle2;
    delete pVehicle3;
    delete pVehicle4;
}

void showMenu() {
    cout << "=== Traffic Simulation System (Console Mode) ===" << endl;
    cout << "Please select a mission to run:" << endl;
    cout << "1. Mission 1 - Memory Management Demo" << endl;
    cout << "2. Mission 1a - Basic Simulation" << endl;
    cout << "3. Mission 2 - Polymorphism Demo" << endl;
    cout << "4. Mission 2b - Interactive Simulation" << endl;
    cout << "5. Mission 3 - Operator Overloading" << endl;
    cout << "0. Exit Program" << endl;
    cout << "===============================================" << endl;
    cout << "Enter your choice (0-5): ";
    cout.flush();
}

int main()
{
    cout.sync_with_stdio(false);
    cin.tie(nullptr);

    int choice = 0;
    bool continueProgram = true;

    cout << "Program started successfully!" << endl;
    cout << "Welcome to Traffic Simulation System!" << endl;
    cout << endl;

    while (continueProgram) {
        showMenu();

        cin >> choice;

        // clear the input buffer
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << endl;

        switch (choice) {
        case 0:
            cout << "Thank you for using Traffic Simulation System. Goodbye!" << endl;
            continueProgram = false;
            break;

        case 1:
            cout << "=== Running Mission 1 - Memory Management Demo ===" << endl;
            vMission_1();
            cout << "=== Mission 1 Completed ===" << endl << endl;
            break;

        case 2:
            cout << "=== Running Mission 1a - Basic Simulation ===" << endl;
            vMission_1a();
            cout << "=== Mission 1a Completed ===" << endl << endl;
            break;

        case 3:
            cout << "=== Running Mission 2 - Polymorphism Demo ===" << endl;
            vMission_2();
            cout << "=== Mission 2 Completed ===" << endl << endl;
            break;

        case 4:
            cout << "=== Running Mission 2b - Interactive Simulation ===" << endl;
            vMission_2b();
            cout << "=== Mission 2b Completed ===" << endl << endl;
            break;

        case 5:
            cout << "=== Running Mission 3 - Operator Overloading ===" << endl;
            vMission_3();
            cout << "=== Mission 3 Completed ===" << endl << endl;
            break;

        default:
            cout << "Invalid choice! Please enter a number between 0-5." << endl << endl;
            break;
        }

        // If not exit option, ask to continue
        if (continueProgram && choice >= 1 && choice <= 5) {
            cout << "Press Enter to return to main menu...";
            cin.get();
            cout << endl;
        }
    }

    return 0;
}