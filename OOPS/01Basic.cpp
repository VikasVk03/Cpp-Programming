#include <iostream>
#include <string>

using namespace std;

class Student
{
    // properties/ attributes
public:
    int Id;
    int age;
    string name;
    int nos;
    float *gpa;

    // constructor: Default or user defined
    Student()
    {
        cout << "Student user defined constructor called." << endl;
    }

    // parameterized constructor
    Student(int Id, int age, string name, int nos, float gpa )
    {
        cout << "Student parameterized constructor is called." << endl;
        this->Id = Id;
        this->age = age;
        this->name = name;
        this->nos = nos;
        this->gpa = new float(gpa);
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
};

int main()
{

    // Student s;
    // s.Id = 1;
    // s.name = "Vikas";
    // s.age = 18;
    // s.nos = 5;

    // Student s(1, 13, "Vikas", 5);
    // Student A = s;
    // Student A(s);

    // cout << A.name << endl;

    // Dynamic allocation or Student pointer .. class pointer

    // Student *s = new Student();
    // s->age = 12;
    // s->name = "Vikas";

    // cout << s->name << endl;

    // delete s;

    Student *S = new Student(1, 12, "Manoj", 7, 9.27);

    cout << S->name << " " << *(S->gpa) << endl;
    S->Study();

    delete S;

    return 0;
}