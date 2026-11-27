#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main() {
    // 1) Read the list of fruits from fruit.txt and print it
    ifstream in("fruit.txt");
    if (!in.is_open()) {
        cout << "Error, file is not opened";
        return 1;
    }

    string line;
    cout << "Fruits in the file:" << endl;
    while (getline(in, line)) {
        cout << line << endl;
    }
    in.close();

    // 2) Print the message "Fresh Fruits" in the same file (append at the end)
    ofstream out("fruit.txt", ios::app);
    if (!out.is_open()) {
        cout << "Error, file is not opened";
        return 1;
    }
    out << "Fresh Fruits" << endl;
    out.close();

    cout << "\"Fresh Fruits\" was added to fruit.txt" << endl;
    return 0;
}
