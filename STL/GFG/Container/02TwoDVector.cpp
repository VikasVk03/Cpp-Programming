#include <iostream>
#include <vector>

using namespace std;

int main()
{

    // int arr[3][4] = {
    //     {1, 2, 3, 4},
    //     {5, 6, 7, 8},
    //     {9, 10, 11, 12}
    // };

    // top to bottom
    // for(int j = 0; j < 4; j++){
    //     for(int i = 0; i < 3; i++){
    //         cout << arr[i][j] << "\t";
    //     }
    //     cout << endl;
    // }

    // left to right
    // for(int i = 0; i < 3; i++){
    //     for(int j = 0; j < 4; j++){
    //         cout << arr[i][j] << "\t";
    //     }
    //     cout << endl;
    // }

    // 2-D vector

    vector<vector<int>> arr = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}};

    // 6 diagonal Traversal other are pending
    for (int i = 0, j = 0; i < arr.size() && j < arr[0].size(); i++, j++)
    {
        cout << arr[i][j] << " ";
    }

    // Boundary traversal
    // int row = arr.size() - 1;
    // int col = arr[0].size() - 1;
    // int top = 0;
    // int bottom = row;
    // int left = 0;
    // int right = col;

    // top
    // for (int j = left; j <= right; j++)
    // {
    //     cout << arr[top][j] << "\t";
    // }
    // cout << endl;

    // left
    // for (int j = top + 1; j <= bottom; j++)
    // {
    //     cout << arr[left][j] << "\t";
    // }

    // for (int r = 0; r < arr.size(); r++)
    // {
    //     for (int c = 0; c < arr[0].size(); c++)
    //     {
    //         if (r == 0 || r == arr.size() - 1)
    //             cout << arr[r][c] << "\t";
    //         if(c == 0 || c == arr[0].size() -1 )
    //         cout << arr[r][c] << "\t";
    //         cout << "\t";
    //     }
    //     cout << endl;
    // }

    // bottom to top
    // for(int r = arr.size() -1; r >= 0; r--){
    //     for(int c = arr[0].size() -1; c >= 0; c--){
    //         cout << arr[r][c] << "\t";
    //     }
    //     cout << endl;
    // }

    // right to left
    // for(int r = 0; r < arr.size(); r++){
    //     for(int c = arr[0].size() - 1; c >=0; c--){
    //         cout << arr[r][c] << " ";
    //     }
    //     cout <<endl;
    // }

    // top to bottom
    // for(int col = 0; col < arr[0].size(); col++){
    //     for(int row = 0; row < arr.size(); row++){
    //         cout << arr[row][col] << " ";
    //     }
    //     cout << endl;
    // }

    // let to right;

    // for(int row = 0; row < arr.size(); row++){
    //     for(int col = 0; col < arr[1].size(); col++){
    //         cout << arr[row][col] << "\t";
    //     }
    //     cout << endl;
    // }

    return 0;
}