#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

int main() {
    // 1) Create grades.txt and write five integer grades
    ofstream out("grades.txt");
    if (!out) { cout << "Error creating file\n"; return 1; }
    int g;
    cout << "Enter 5 grades: ";
    for (int i = 0; i < 5; i++) { cin >> g; out << g << "\n"; }
    out.close();

    // 2) Read and print the grades using a correct reading loop
    ifstream in("grades.txt");
    if (!in) { cout << "Error reading file\n"; return 1; }
    while (in >> g) cout << g << " ";
    cout << "\n";
    in.close();

    // 3) Ask for a grade to delete, copy the rest to a temporary file
    int del;
    cout << "Grade to delete: ";
    cin >> del;

    ifstream src("grades.txt");
    ofstream tmp("temp.txt");
    if (!src || !tmp) { cout << "Error opening files\n"; return 1; }
    while (src >> g) if (g != del) tmp << g << "\n";
    src.close();
    tmp.close();

    // 4) Replace the original file and show a success or error message
    remove("grades.txt");
    if (rename("temp.txt", "grades.txt") == 0) cout << "Updated successfully\n";
    else cout << "Error replacing file\n";
    return 0;
}
