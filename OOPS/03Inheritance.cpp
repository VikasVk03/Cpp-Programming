#include <iostream>
#include <string>

using namespace std;

class Vehicle
{
protected:
    string name;
    string model;
    int noOfTyres;

public:
    Vehicle(string _name, string _model, int _noOfTyres)
    {
        cout << "I am inside Vehicle constructor " << endl;
        this->name = _name;
        this->model = _model;
        this->noOfTyres = _noOfTyres;
    }

    string getName()
    {
        return this->name;
    }

    void start_engine()
    {
        cout << "Engine is Starting " << name << " " << model << endl;
    }

    void stop_engine()
    {
        cout << "Engine is Stoping " << name << " " << model << endl;
    }

    ~Vehicle(){
        cout << "I am inside Vehicle destructor" << endl;
    }
};

class Car : public Vehicle
{
protected:
    int noOfDoors;
    string transmissionType;

public:
    Car(string _name, string _model, int _noOfTyres, int _noOfDoors, string _transmissionType) : Vehicle(_name, _model, _noOfTyres)
    {
        cout << "I am inside Car constructor " << endl;
        this->noOfDoors = _noOfDoors;
        this->transmissionType = _transmissionType;
    }

    void StartAc()
    {
        cout << "AC has started of " << name << endl;
    }

    ~Car(){
        cout << "I am inside Car destructor" << endl;
    }
};

class MotorCycle : public Vehicle
{
protected:
    string handleBarStyle;
    string suspensionType;

public:
    MotorCycle(string _name, string _model, int _noOfTyres, string _handleBarStyle, string _suspensionType) : Vehicle(_name, _model, _noOfTyres)
    {
        cout << "I am inside MotorCycle constructor " << endl;
        this->handleBarStyle = _handleBarStyle;
        this->suspensionType = _suspensionType;
    }

    void wheelie(){
        cout << "Wheelie is done by " << name << endl;
    }

    ~MotorCycle(){
        cout << "I am inside MotorCycle destructor" << endl;
    }
};

int main()
{

    // Car A("Maruti 800", "lxi", 4, 4, "Manual");
    // A.start_engine();
    // A.StartAc();
    // A.stop_engine();

    MotorCycle A("Splender", "FX", 2, "Upper right", "Hard");
    A.start_engine();
    A.wheelie();

    return 0;
}