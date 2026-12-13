#include <iostream>
#include <vector>

using namespace std;

int main()
{
    /* vector<int> v(10, 0);

    v.push_back(10);
    v.push_back(20);
    v.push_back(30);
    v.push_back(40); */

    // cout << "Size: " << v.size() << endl;

    // v.pop_back();

    // cout << "First element: " << v.front() << endl;
    // cout << "Last element: " << v.back() << endl;

    // cout << "is vector empty: " << static_cast<bool>(v.empty());

    //     v.insert(v.begin(), 50);

    //     v.erase(v.begin());

    //     v.insert(v.begin(), 60);

    //    for(vector<int>::iterator i = v.begin(); i < v.end(); i++)
    //    {
    //     cout << *i << " ";
    //    }

    /*  vector<int> first;
     vector<int> second;

     first.push_back(10);
     first.push_back(11);
     first.push_back(12);
     first.push_back(13);

     second.push_back(100);
     second.push_back(200);
     second.push_back(300);
     second.push_back(400);

     cout << "before swap: \n";
     cout << "first : ";
     for (vector<int>::iterator i = first.begin(); i < first.end(); i++)
         cout << *i << " ";

     cout << endl;

     cout << "second: ";
     for (vector<int>::iterator i = second.begin(); i < second.end(); i++)
         cout << *i << " ";
     cout << endl;

     first.swap(second);

     cout << "After swapping: ";
     cout << "First: ";

     for (vector<int>::iterator i = first.begin(); i < first.end(); i++)
         cout << *i << " ";

     cout << endl;

     cout << "Second: ";
     for (vector<int>::iterator i = second.begin(); i < second.end(); i++)
         cout << *i << " ";

     cout << endl;
     cout << "For Each loop: \n";

     for (auto &&i : first)
     {
         cout << i << " ";
     }

     cout << "\n Second \n";
     for( int i : second)
     cout << i << " "; */

    /* vector<vector<int>> Arr(5, vector<int>(6, 0));

    Arr[2][3] = 200;

    cout << Arr[2][3] << endl;

    int rowcount = Arr.size();
    int colCount = Arr[0].size();

    cout << rowcount << " " << colCount;

    vector<vector<int>>Ar(5); */

    /*   vector<int> vec = {10, 20, 30, 40, 50, 60, 70, 80};

      vector<int>::iterator it = vec.begin();

      cout << *it << endl;

      std::advance(it, 5); */

    // cout << *it << endl;

    // std::advance(it, -2);

    // cout << *it << endl;

    /*  vec.insert(it, 40000);
     cout << endl;
     for (int i : vec)
     {
         cout << i << " ";
     } */

    /*    vector<vector<int>>matrix = {
           {1,2,3},
           {4,5,6},
           {7,8,9}
       };

       vector<vector<int>>::iterator it = matrix.begin();

       while (it != matrix.end())
       {
           vector<int>::iterator inner = it->begin();

           while(inner != it->end()) {
               cout << *inner << " ";
               inner++;
           };

           cout << endl;
           it++;
       }
        */

    /* vector<int> arr = {2, -1, 5, -1, 8, -5, 6, 10, -22, 30, -22, 55, -80, 50, 70, -99};

    int n = arr.size();

    int k = 7;

    int maxSum = 0;
    vector<int> indices = {-1, -1};

    for (int i = 0; i <= n - k; i++)
    {
        int sum = 0;
        int j = i;

        while (j < i + k)
        {
            sum += arr[j];
            j++;
        }

        if (sum > maxSum)
        {
            maxSum = sum;

            indices[0] = i;
            indices[1] = j - 1;
        }
    }

    cout << maxSum << " " << indices[0] << " " << indices[1] << endl;
    cout << n << endl; */


    // vector<int> v = {10,20,30,40,50};

    // for(int x: v){
    //     cout << x << " ";

    // }
    // cout << endl;

    // v.push_back(20);
    // v.push_back(30);
    // v.push_back(50);
    // v.push_back(60);

    // vector<int>::iterator it = v.begin();

    // v.insert( it + 3, 500);

    // while(it != v.end()){
    //     cout << *it << " ";
    //     it++;
    // }

    /* vector<char> v = {'a', 'b', 'c'};

    v.push_back('z');

    vector<char>::iterator it = v.begin();

    while(it != v.end()){
        cout << *it << " ";
        it++;
    } */



    return 0;
}