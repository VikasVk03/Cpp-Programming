#include <iostream>

using namespace std;

class Complex
{
public:
    int real;
    int imag;

    Complex()
    {
        real = imag = -1;
    }

    Complex(int r, int i) : real(r), imag(i) {}

    void print()
    {
        printf("%d + i%d\n", this->real, this->imag);
    }

    // syntax for operator overloading
    // Return_type operator<operator_symbol>(arg){
    //     write your function
    // }

    // addition + overloading
    Complex operator+(const Complex &B)
    {
        // this point to A instances as A + B, B is taken as arg
        Complex temp;
        temp.real = this->real + B.real;
        temp.imag = this->imag + B.imag;

        return temp;
    }

    // substraction - overloading
    Complex operator-(const Complex &B)
    {
        // this points to A instances as A - B, B is taken as arg
        Complex temp;
        temp.real = this->real - B.real;
        temp.imag = this->imag - B.imag;

        return temp;
    }

    // equality == overloading
    bool operator==(const Complex &B)
    {
        // this points to A instances as A - B, B is taken as arg
       return (this->real == B.real) && (this->imag == B.imag);
    }
};

int main()
{
    Complex A(5, 5);
    A.print();

    Complex B(5, 6);
    B.print();

    Complex C = A + B;
    C.print();

    Complex D = A - B;
    D.print();

    bool e = A == B;

    cout << e << endl;

    return 0;
}