#include <iostream>
#include <vector>
#include <memory>
#include "Vehicle.h"
#include "Car.h"
#include "Bike.h"
#define EPSILON 0.00000000001

//Globale Zeit
double dGlobalTime = 0.0;

void vMission_1()
{
	//statische Elemente
    Vehicle vehicle_1("A", 120);
	Vehicle vehicle_2("B", 60);

	//dynamische Elemente
	Vehicle *vehicle_3 = new Vehicle("C");
	Vehicle *vehicle_4 = new Vehicle("D");

	//Loeschung der dynamische Elemente
	delete vehicle_3;
	delete vehicle_4;

	//Verwendung von SmartPointer 
	//unique
	auto a_ptr = make_unique<Vehicle>("E");
	auto b_ptr = make_unique<Vehicle>("F");
	//shared
	auto c_ptr = make_shared<Vehicle>("G");
	auto d_ptr = make_shared<Vehicle>("H");

	cout << "The number of reference before the allocation: " << c_ptr.use_count() << endl;
	auto e_ptr = c_ptr;
	cout << "The number of reference after the allocation: " << c_ptr.use_count() << endl;

	//Vektor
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

	//Vektor mit unique gespeichert
	vector<unique_ptr<Vehicle>> vektor;
	vektor.push_back(make_unique<Vehicle>(Vehicle("A", 100)));
	vektor.push_back(make_unique<Vehicle>(Vehicle("B", 50)));
	vektor.push_back(make_unique<Vehicle>(Vehicle("C", 150)));


	for (dGlobalTime = 0.0; dGlobalTime <= 10.0; dGlobalTime += 0.1)
	{
		cout << "The global time is: " << dGlobalTime << endl;
		cout << endl;
		Vehicle::vKopf();

		for (int i = 0; i < vektor.size(); i++)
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

		for (int i = 0; i < allvektor.size(); i++)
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
	//Anzahl zu simulierender Fahrzeuge einlesen 
	cout << "Please input the number of cars to be generated : ";
	string sAnzCar;
	cin >> sAnzCar;

	cout << "Please input the number of bikes to be generated : ";
	string sAnzBike;
	cin >> sAnzBike;

	//Eingelesene Werte konvertieren 
	int iAnzCar = stoi(sAnzCar);
	int iAnzBike = stoi(sAnzBike);

	//vector mit Fahrzeugen 
	vector<unique_ptr<Vehicle>> allvektor;

	//Einlesen der PKW 
	cout << "Please input the data of the car: " << endl;
	for (int i = 0; i < iAnzCar; i++)
	{
		//Temporaere Variablen zum einlesen 
		string sName;
		string sMaxSpeed;
		string sTankVolumn;
		string sConsume;

		//Fahrzeugdaten Einlesen 
		cout << "Name: ";
		cin >> sName;
		cout << "Max Speed: ";
		cin >> sMaxSpeed;
		cout << "TankVolumn: ";
		cin >> sTankVolumn;
		cout << "Consumption of oil: ";
		cin >> sConsume;

		//Eingabe konvertieren 
		double dMaxSpeed = stod(sMaxSpeed);
		double dTankVolumn = stod(sTankVolumn);
		double dConsume = stod(sConsume);

		allvektor.push_back(make_unique<Car>(sName, dMaxSpeed, dTankVolumn, dConsume));
	}

	//Einlesen der Fahrraeder  
	cout << "Please input the data of the bicylce: " << endl;
	for (int i = 0; i < iAnzBike; i++)
	{
		//Temporaere Variablen zum einlesen 
		string sMaxSpeed;
		string sName;

		//Fahrzeugdaten Einlesen 
		cout << "Name: ";
		cin >> sName;
		cout << "Max Speed: ";
		cin >> sMaxSpeed;

		//Eingabe konvertieren 
		double dMaxSpeed = stod(sMaxSpeed);

		allvektor.push_back(make_unique<Bike>(sName, dMaxSpeed));
	}

	for (dGlobalTime = 0.0; dGlobalTime <= 15.0; dGlobalTime += 0.1)
	{
		cout << "The global time is: " << dGlobalTime << endl;
		cout << endl;
		Vehicle::vKopf();

		for (int i = 0; i < allvektor.size(); i++)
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
	cout << *pVehicle1 << endl<< *pVehicle2 << endl;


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
}

int main()
{
	//vAufgabe_1();
	//vAufgabe_1a();
	vMission_2();
	//vAufgabe_2a();
	//vAufgabe_2b();
	//vAufgabe_3();
	cin.get();
	return 0;
}