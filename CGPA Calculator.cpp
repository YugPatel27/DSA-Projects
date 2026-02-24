#include <iostream>
using namespace std;

int main() {
    int n;
    cout << "Enter the number of subjects: ";
    cin >> n;
    float grade[n], credit[n], sum = 0, total_credit = 0;
    for (int i = 0; i < n; i++) {
        cout << "Enter the grade for subject " << i + 1 << ": ";
        cin >> grade[i];
        cout << "Enter the credit for subject " << i + 1 << ": ";
        cin >> credit[i];
        sum += grade[i] * credit[i];
        total_credit += credit[i];
    }
    float cgpa = sum / total_credit;
    cout << "Your CGPA is: " << cgpa;
    return 0;
}
