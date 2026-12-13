#include <iostream>
#include <vector>

using namespace std;


int main()
{
    vector<int> arr = {8, 2, 4, 5, 3, 7, 1};
    int missing = 0;

    int n = arr.size() + 1;
    int arrSum = 0;

    for(int i:arr){
        arrSum += i;
    }

    int sum = (n*(n+1))/2;
    missing = sum - arrSum;


    cout << "Missing NO. " << missing << endl;



    return 0;
}