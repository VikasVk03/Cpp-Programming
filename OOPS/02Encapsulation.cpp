#include <iostream>

using namespace std;

class Student
{
    // properties/ attributes
private:
    int Id;
    int age;
    string name;
    int nos;

    float *gpa;
    string gf;

public:
    // setter: used for setting properties
    void setGpa(int a)
    {
        // this give layer of authentication
        *this->gpa = a;
    }

    // getter: used for getting properties
    float getGpa() const
    {
        return *this->gpa;
    }

    int getAge() const
    {
        return this->age;
    }

    // constructor: Default or user defined
    Student()
    {
        cout << "Student user defined constructor called." << endl;
    }

    // parameterized constructor
    Student(int Id, int age, string name, int nos, float gpa, string gf)
    {
        cout << "Student parameterized constructor is called." << endl;
        this->Id = Id;
        this->age = age;
        this->name = name;
        this->nos = nos;
        this->gpa = new float(gpa);
        this->gf = gf;
    }

    // copy constructor
    Student(const Student &srcobj)
    {
        cout << "Student copy constructor is called." << endl;
        this->Id = srcobj.Id;
        this->age = srcobj.age;
        this->name = srcobj.name;
        this->nos = srcobj.nos;
    }
    // behavior / methods / functions
    void Study()
    {
        cout << this->name << " Studying" << endl;
    }
    void Sleep()
    {
        cout << this->name << " Sleeping" << endl;
    }
    void Bunk()
    {
        cout << this->name << " Bunking" << endl;
    }

    // Destructor: Default or user defined
    ~Student()
    {
        cout << "Student user defined destructor called." << endl;
        delete this->gpa;
    }

private:
    void chatting()
    {
        cout << this->name << " chatting with gf" << endl;
    }
};

int main()
{
    Student A(1, 17, "Rock", 6, 9, "Paper");

    cout << A.getGpa() << endl;
    A.setGpa(7);
    cout << A.getGpa() << endl;

    return 0;
}