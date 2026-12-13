#include <iostream>
#include <list>
int main()
{
    using namespace std;

    /* list<int> myList;

    myList.push_back(10);
    myList.push_back(20);
    myList.push_back(30);
    myList.push_back(40);

    
    // cout << *it << endl;
    
    myList.push_front(100);
    myList.push_front(200);
    myList.push_front(300);
    myList.push_front(400);
    myList.push_back(40);
    myList.push_back(50);
    myList.push_back(40);
    myList.push_front(50);
    myList.push_front(60); */
    
    // cout << "Before removing \n";
    // for (int i : myList)
    //     cout << i << "->";
    
    // myList.remove(40);
    // myList.remove_if(*it == 60 );
    // cout << "\nAfter removing \n";
    // for (int i : myList)
    //     cout << i << "->";
    
    // myList.clear();
    
    //cout << myList.front() << " " << myList.back();
    
    // list<int>::iterator it = myList.begin();

    /* list<int>::iterator it = myList.begin();

    for( int i : myList){
        cout << i << " ";
    }
    cout << endl;
    cout << *it << endl;
    std::advance(it, 5);
    cout << *it << endl;
    std::advance(it, -2);
    cout << *it << endl; */

    list<int>myList;

    myList.push_back(10);
    myList.push_back(20);
    myList.push_back(30);
    myList.push_back(40);

    cout << "List Element: ";
    for( int i : myList)
    cout << i << " ";
    cout << endl;

    list<int>::iterator it = myList.begin();

    std::advance(it, 2);

    myList.insert(it, 5);

    cout << "\n List Element: ";
    for( int i : myList)
    cout << i << " ";
    cout << endl;

    

    return 0;
}