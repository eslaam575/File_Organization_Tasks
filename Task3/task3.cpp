#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
using namespace std;

int main() {
    // 1) Write "Hello Everybody" on welcome.txt
    ofstream out("welcome.txt");
    if (!out.is_open()) {
        cout << "Error, file is not opened";
        return 1;
    }
    out << "Hello Everybody";
    out.close();

    // 2) Open the file for reading and writing
    fstream file("welcome.txt", ios::in | ios::out);
    if (!file.is_open()) {
        cout << "Error, file is not opened";
        return 1;
    }

    string text;
    getline(file, text);              // read the sentence
    size_t pos = text.find("body");   // where "body" starts (position 11)
    if (pos == string::npos) {
        cout << "The word \"body\" was not found";
        return 1;
    }

    file.clear();                     // clear the end-of-file flag after reading
    file.seekp(pos);                  // move the put pointer to "body"
    cout << "Put pointer position: " << file.tellp() << endl;
    file << "one";                    // overwrite "bod" with "one"
    file.close();

    // "body" has 4 letters but "one" has 3, so cut the extra letter 'y'
    filesystem::resize_file("welcome.txt", text.size() - 4 + 3);

    // 3) Print the final result from the same file
    ifstream in("welcome.txt");
    getline(in, text);
    in.close();
    cout << "Final result: " << text << endl;
    return 0;
}
