#include <iostream>

using namespace std;

class Shape
{
public:
     void draw()
    {
        cout << "Generic drawing..." << endl;
    }
};

class Circle : public Shape
{
public:
    void draw() 
    {
        cout << "Circle is drawing..." << endl;
    }
};

class Rectangle : public Shape
{
public:
    void draw() 
    {
        cout << "Rectangle is drawing..." << endl;
    }
};

class Triangle : public Shape
{
public:
    void draw() 
    {
        cout << "Triangle is drawing..." << endl;
    }
};

// agar me base class ke pointer se relevant method ko call krna chahta hun toh mujhe base class ke method ko virtual banana hoga taki me compiler ko bol saku ki konsa method call krna hai ye run time pe deduce krke decide krna

// virtual keyword gives late binding and without it early binding.

// understand early binding vs late binding

// override is keyword used to say if same method is present in base class just override it and use derived class method

void ShapeDrawing(Shape *s)
{
    s->draw(); // draw is polymorphic
}

int main()
{

    // Circle c;
    // Rectangle r;

    // Shape *s = new Triangle();

    // ShapeDrawing(s);

    // * upcasting and downcasting

    // without virtual

    Shape *s = new Shape();

    s->draw();

    // upcasting  -- mene variable banaya base class but hold kr rha hun child class ko, child ka object banake parent me hold kr rahe ho
    Shape *sp = new Triangle();
    sp->draw();
    
    // downcast -- parent ka object banake child me hold kr rahe hai
    Shape *s2 = new Shape();
    Circle *c = (Circle *) s2;
    c->draw();


    return 0;
}