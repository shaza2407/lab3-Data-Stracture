#include <iostream>
using namespace std;
void InsertionSort(int *arr , int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = key;
    }
}
int main() {
    int size;
    cin >> size;
    int arr[size];
    for (int &a : arr) {
        cin >> a;
    }

    InsertionSort(arr , size);
    for (const int &a : arr)
        cout << a << " ";

    cout << endl;
}