// Abstraction divides code into two - interface and implementation

#include <iostream>
#include "05bird.h"

using namespace std;

void BirdDoesSomething(Bird *bird)
{
    bird->eat();
    bird->fly();
    bird->eat();
    bird->fly();
}

int main()
{

    Bird *bird = new Sparrow();
    BirdDoesSomething(bird);

    return 0;
}